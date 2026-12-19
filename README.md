# Sensor Storage Engine

## Description

**Sensor Storage Engine** est un moteur de stockage en mémoire développé en C++20 pour la gestion de données de capteurs.

Le projet permet d'ajouter, rechercher, modifier, supprimer et parcourir des capteurs. Il propose deux stratégies de stockage différentes afin de comparer leurs performances :

- **MapStorage** : utilise `std::map` pour stocker les capteurs avec des identifiants ordonnés.
- **HashStorage** : utilise `std::unordered_map` pour optimiser les opérations d'accès par identifiant.

Le projet met également en pratique plusieurs patrons de conception (*Design Patterns*) et des concepts de gestion mémoire en C++.

## Objectifs du projet

- Développer un moteur de stockage en mémoire.
- Comparer les performances de `std::map` et `std::unordered_map`.
- Appliquer les patrons de conception Strategy, Factory, Facade et Decorator.
- Mesurer les performances avec différentes tailles de données.
- Étudier le coût de l'instrumentation sur les opérations de stockage.
- Comprendre les avantages et les limites de chaque stratégie.

## Technologies utilisées

- **Langage :** C++20
- **Conteneurs STL :** `std::map`, `std::unordered_map`
- **Gestion mémoire :** RAII, `std::unique_ptr`
- **Mesure des performances :** `std::chrono::steady_clock`
- **Build system :** CMake
- **Environnement :** Visual Studio Code

## Architecture du projet

```text
SensorStorage/
│
├── include/
│   ├── Sensor.h
│   ├── IStorage.h
│   ├── MapStorage.h
│   ├── HashStorage.h
│   ├── StorageManager.h
│   ├── StorageFactory.h
│   ├── InstrumentedStorage.h
│   ├── Benchmark.h
│   └── StorageStats.h
│
├── src/
│   ├── Sensor.cpp
│   ├── MapStorage.cpp
│   ├── HashStorage.cpp
│   ├── StorageManager.cpp
│   ├── StorageFactory.cpp
│   ├── InstrumentedStorage.cpp
│   ├── Benchmark.cpp
│   └── main.cpp
│
├── tests/
├── docs/
├── CMakeLists.txt
└── README.md
```

## Design Patterns

| Pattern | Utilisation |
|---|---|
| Strategy | Permet de choisir entre MapStorage et HashStorage. |
| Factory | Crée l'implémentation de stockage souhaitée. |
| Facade | Centralise les opérations à travers StorageManager. |
| Decorator | Ajoute des fonctionnalités de mesure sans modifier les classes de stockage. |

## Fonctionnalités implémentées

- [x] Gestion des capteurs : ajout, recherche, modification et suppression.
- [x] Parcours complet des capteurs.
- [x] Recherche par intervalle d'identifiants.
- [x] Filtrage par type, état et localisation.
- [x] Calcul des statistiques.
- [x] Changement de stratégie de stockage.
- [x] Instrumentation avec Decorator.
- [x] Benchmarks de performance B01 à B06.
- [ ] Tests fonctionnels T01 à T10.
- [ ] Validation avec AddressSanitizer.
- [ ] Documentation UML.

## Compilation et exécution

### Prérequis

- Un compilateur compatible C++20.
- CMake 3.20 ou supérieur.

### Compilation avec CMake

```bash
cmake -S . -B build
cmake --build build
```

### Exécution sous Windows

```powershell
.\build\Debug\SensorStorage.exe
```

Le chemin exact de l'exécutable dépend du générateur CMake utilisé.

## Benchmarks

Les performances sont évaluées avec deux implémentations :

- MapStorage (`std::map`)
- HashStorage (`std::unordered_map`)

### Configuration des tests

| Paramètre | Valeur |
|---|---|
| Tailles des données | 1 000, 10 000 et 100 000 capteurs |
| Répétitions par test | 5 |
| Nombre d'exécutions complètes | 4 |
| Mesure du temps | `std::chrono::steady_clock` |
| Unité | Millisecondes (ms) |

Les opérations mesurées sont :

1. Insertion
2. Recherche exacte
3. Suppression
4. Parcours complet
5. Recherche par intervalle
6. Coût du Decorator avec et sans instrumentation

### 1. Comparaison des stratégies de stockage

Le tableau suivant présente les temps moyens obtenus pour 100 000 capteurs, calculés à partir des quatre exécutions.

| Opération | MapStorage (ms) | HashStorage (ms) | Meilleure stratégie |
|---|---:|---:|---|
| Insertion | 88.70 | 47.29 | HashStorage |
| Recherche exacte | 59.14 | 31.52 | HashStorage |
| Suppression | 68.58 | 24.60 | HashStorage |
| Parcours complet | 54.74 | 54.72 | Très proche |
| Recherche par intervalle | 53.04 | 465.53 | MapStorage |

### 2. Interprétation des résultats

Les résultats montrent des différences importantes entre les deux stratégies.

- **Insertion :** HashStorage est plus rapide grâce à l'utilisation d'une table de hachage.
- **Recherche exacte :** HashStorage offre un meilleur temps d'accès moyen par identifiant.
- **Suppression :** HashStorage présente également de meilleures performances.
- **Parcours complet :** les deux stratégies obtiennent des résultats presque identiques.
- **Recherche par intervalle :** MapStorage est nettement plus performant grâce au classement automatique des identifiants. HashStorage doit parcourir les éléments pour trouver ceux qui appartiennent à l'intervalle demandé.

Ces observations montrent que le choix de la structure dépend principalement du type d'opérations à effectuer.

### 3. Coût du Decorator

Le Decorator permet d'ajouter une instrumentation aux opérations de stockage, notamment le comptage des opérations et la mesure de leur durée.

Le tableau suivant présente le surcoût moyen de cette instrumentation pour 100 000 capteurs.

| Opération | MapStorage | HashStorage |
|---|---:|---:|
| Insertion | 21.08 % | 41.33 % |
| Recherche | 28.44 % | 44.50 % |
| Modification | 12.55 % | 30.08 % |
| Suppression | 32.63 % | 61.89 % |

### 4. Interprétation du coût du Decorator

L'ajout du Decorator entraîne généralement une augmentation du temps d'exécution.

Cette augmentation s'explique par les opérations supplémentaires nécessaires à l'instrumentation : lecture de l'horloge, mise à jour des compteurs et délégation des appels vers le stockage initial.

On remarque que :

- Le surcoût est généralement plus important avec HashStorage.
- La suppression est l'opération la plus impactée, avec un surcoût moyen de 61.89 %.
- La modification présente un surcoût plus faible, particulièrement avec MapStorage (12.55 %).

Le Decorator apporte donc des fonctionnalités utiles pour observer et analyser le comportement du moteur, mais cette instrumentation a un coût en matière de performance.

### 5. Conclusion des benchmarks

Les benchmarks montrent que HashStorage est particulièrement adapté aux opérations fréquentes d'insertion, de recherche exacte et de suppression.

En revanche, MapStorage est plus approprié lorsque les opérations nécessitent un accès ordonné aux données, notamment pour les recherches par intervalle.

Le choix de la stratégie doit donc dépendre des besoins de l'application. Il n'existe pas une seule structure optimale pour toutes les opérations.

Les mesures du Decorator montrent également l'importance de prendre en compte le coût de l'instrumentation lorsqu'on souhaite surveiller les performances d'un système.

*Remarque : les temps présentés sont des moyennes expérimentales obtenues sur la machine utilisée pendant les tests. Ils peuvent varier selon l'environnement d'exécution.*

## État du projet

Le moteur de stockage, les stratégies de stockage, les patrons de conception et les benchmarks B01 à B06 sont implémentés.

Les tests fonctionnels, la validation mémoire et la documentation UML restent à finaliser.

## Auteur

**BENNOUR Rafaa**

Projet académique – C++20  
FST Mohammedia