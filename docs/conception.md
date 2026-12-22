# Conception : architecture et Design Patterns

Diagramme de classes détaillé : [classe.puml](classe.puml) (PlantUML). La version ci-dessous est simplifiée.

```mermaid
classDiagram
    direction LR

    class IStorage {
        <<interface>>
        +add(Sensor)
        +find(int) optional~Sensor~
        +update(int, Sensor) bool
        +remove(int) bool
        +getAll() vector~Sensor~
        +getRange(int, int) vector~Sensor~
        +filterByType / Status / Location()
        +getStatistics() StorageStats
        +clear()
    }
    class MapStorage { -map~int,Sensor~ sensors }
    class HashStorage { -unordered_map~int,Sensor~ sensors }
    class InstrumentedStorage {
        <<Decorator>>
        -unique_ptr~IStorage~ innerStorage
        -compteurs et durées
        +displayStatistics()
        +setInnerStorage(unique_ptr~IStorage~)
    }
    class StorageFactory {
        <<Factory>>
        +create(StorageType)$ unique_ptr~IStorage~
    }
    class StorageManager {
        <<Facade>>
        -unique_ptr~IStorage~ storage
        -StorageType currentType
        +addSensor() findSensor() updateSensor() removeSensor()
        +changeStrategy(StorageType)
        +enableInstrumentation()
    }
    class Sensor {
        -id, name, location, type
        -value, timestamp, active
    }
    class SensorFileManager {
        +load()$
        +save()$
    }
    class Benchmark { +run()$ }

    IStorage <|.. MapStorage
    IStorage <|.. HashStorage
    IStorage <|.. InstrumentedStorage
    InstrumentedStorage *-- IStorage
    StorageManager *-- IStorage
    StorageManager ..> StorageFactory
    StorageFactory ..> MapStorage
    StorageFactory ..> HashStorage
    MapStorage *-- Sensor
    HashStorage *-- Sensor
    SensorFileManager ..> StorageManager
    Benchmark ..> StorageFactory
```

## Flux principal

`main` (console) → `StorageManager` (Facade) → `IStorage` (Strategy) → `MapStorage` ou `HashStorage`, éventuellement enveloppé par `InstrumentedStorage` (Decorator).

## Responsabilités des classes

| Classe | Responsabilité unique | Ce qu'elle ne fait pas |
|---|---|---|
| `Sensor` | Représenter un capteur et **garantir sa validité** : le constructeur et les setters refusent les données invalides | Ne sait pas où elle est stockée |
| `IStorage` | Définir le contrat commun à toutes les stratégies de stockage | Aucune implémentation |
| `MapStorage` | Stocker les capteurs triés par ID (`std::map`) : parcours ordonné, intervalle en O(log n + k) | Aucun affichage, aucune instrumentation |
| `HashStorage` | Stocker les capteurs par hachage (`std::unordered_map`) : accès en O(1) en moyenne | Aucun ordre interne (tri explicite pour `getAll` et `getRange`) |
| `InstrumentedStorage` | Compter les opérations et mesurer leur durée, **puis déléguer** au stockage enveloppé | Ne stocke aucun capteur lui-même |
| `StorageFactory` | Centraliser la création d'une stratégie à partir d'un `StorageType` | Ne garde aucune instance |
| `StorageManager` | Point d'entrée unique de l'application : déléguer les opérations, changer de stratégie sans perte, activer l'instrumentation | Ne connaît pas les détails de `std::map` ou `std::unordered_map` |
| `SensorFileManager` | Charger et sauvegarder les capteurs en CSV (sauvegarde atomique via un fichier temporaire) | Ne modifie pas les règles de stockage |
| `Benchmark` | Mesurer B01 à B06 avec `steady_clock` (moyenne de 5 répétitions) et écrire les résultats dans `results/benchmarks.txt` | N'utilise pas la Facade, pour mesurer les stratégies sans intermédiaire |
| `main` | Interface console : saisie sécurisée, menus, affichage | Aucune logique de stockage |

## Justification des Design Patterns

### Strategy : `IStorage`, `MapStorage`, `HashStorage`
Les deux structures ont des compromis opposés : `std::map` est ordonnée, en O(log n), et efficace sur les intervalles ; `std::unordered_map` est en O(1) en moyenne mais sans ordre. L'interface commune permet de les **interchanger à l'exécution** (F11) sans modifier le code client. On peut aussi ajouter une nouvelle stratégie, par exemple `HybridStorage`, sans toucher au reste du code (principe ouvert/fermé).

### Factory : `StorageFactory`
La création d'une stratégie à partir d'un `StorageType` se fait à **un seul endroit**. `StorageManager` et `Benchmark` ne font jamais `new MapStorage`. Ajouter une stratégie ne demande de modifier que la Factory et l'enum.

### Facade : `StorageManager`
L'application console n'utilise qu'une seule classe. La Facade cache la stratégie active, la migration des données lors d'un changement de stratégie (T07) et l'ajout du Decorator.

### Decorator : `InstrumentedStorage`
L'instrumentation (compteurs et durées) est ajoutée **sans modifier** `MapStorage` ni `HashStorage`. Le Decorator implémente `IStorage`, il est donc transparent pour la Facade. Il possède le stockage réel via un `unique_ptr`. Lors d'un changement de stratégie, `setInnerStorage` remplace le stockage interne en **conservant les compteurs**. Son coût est mesuré par le benchmark B06.

## Gestion mémoire (M01, M02, M07, M08)

- **RAII :** aucun `new` ni `delete` manuel. Les conteneurs STL et les `unique_ptr` libèrent leurs ressources dans leur destructeur. Dans le benchmark, `CoutTee` restaure `std::cout` dans son destructeur, même en cas d'exception.
- **unique_ptr :** `StorageManager` et `InstrumentedStorage` possèdent leur stockage de façon exclusive. Un `shared_ptr` n'aurait pas d'intérêt ici : il n'y a pas de propriété partagée.
- **shared_ptr / weak_ptr :** étudiés à part, dans [tests/memory_demo.cpp](../tests/memory_demo.cpp) (M03).
- **Cohérence en cas d'exception :**
  - `changeStrategy` remplit d'abord un nouveau stockage, puis le substitue à l'ancien. Une exception pendant la migration laisse l'ancien stockage intact.
  - Les setters de `Sensor` valident la donnée avant de l'affecter.
  - `SensorFileManager::save` écrit d'abord dans un fichier temporaire.
- **Vérification :** les tests et les démos sont exécutés sous AddressSanitizer (T09), sans fuite ni accès invalide.
- **Itérateurs :** voir [iterateurs.md](iterateurs.md) (M04, M05).
