# Invalidation des itérateurs (M04 / M05)

Démonstration exécutable : [tests/iterator_demo.cpp](../tests/iterator_demo.cpp).

## Règles par conteneur

| Conteneur | `insert` / `emplace` | `erase` | `rehash` / réallocation |
|---|---|---|---|
| `std::map` | Aucun itérateur invalidé | Seul l'itérateur de l'élément supprimé | Sans objet |
| `std::unordered_map` | Itérateurs invalidés **si l'insertion provoque un rehash** | Seul l'itérateur de l'élément supprimé | Tous les **itérateurs** invalidés ; les références et pointeurs vers les éléments restent valides |
| `std::vector` | Tout est invalidé si `size() > capacity()` (réallocation), sinon seulement à partir du point d'insertion | Tout à partir de l'élément supprimé | Itérateurs, références et pointeurs tous invalidés |

## Situation 1 : `erase` pendant un parcours de `std::map`

**Code incorrect**

```cpp
for (auto it = sensors.begin(); it != sensors.end(); ++it)
    if (!it->second.isActive())
        sensors.erase(it);      // it est invalide, puis ++it
```

**Cause :** `erase(it)` détruit le nœud. L'incrémentation suivante lit de la mémoire libérée, ce qui est un comportement indéfini.

**Correction :** utiliser l'itérateur renvoyé par `erase`, ou `std::erase_if` (C++20).

```cpp
for (auto it = sensors.begin(); it != sensors.end(); )
    it = it->second.isActive() ? std::next(it) : sensors.erase(it);
```

## Situation 2 : rehash de `std::unordered_map`

**Code incorrect**

```cpp
auto it = sensors.find(1);
for (int id = 3; id <= 1000; ++id)
    sensors.emplace(id, ...);    // dépasse max_load_factor -> rehash
++it;                            // itérateur invalide
```

**Cause :** quand le facteur de charge dépasse `max_load_factor()`, la table est reconstruite avec plus de buckets. Les itérateurs, qui dépendent des buckets, sont alors invalides. Les références et pointeurs vers les éléments restent valides, car les nœuds ne sont pas déplacés.

**Correction :** refaire `find()` après des insertions, ou appeler `reserve(n)` avant d'insérer pour éviter le rehash.

## Situation 3 : réallocation de `std::vector`

`getAll()`, `getRange()` et les filtres renvoient un `std::vector<Sensor>`.

**Code incorrect**

```cpp
auto sensors = manager.getAllSensors();
Sensor& first = sensors[0];
sensors.push_back(other);        // réallocation possible
std::cout << first.getName();    // référence pendante
```

**Cause :** lorsque `size()` dépasse `capacity()`, le vecteur alloue un nouveau bloc, déplace les éléments et libère l'ancien bloc.

**Correction :** conserver un index plutôt qu'une référence, ou appeler `reserve()` avant les insertions.

## Choix faits dans le projet pour éviter les références pendantes (M05)

- `IStorage::find` renvoie un `std::optional<Sensor>`, donc une **copie**, et non un pointeur ou une référence vers l'intérieur du conteneur. Le résultat reste valide même après un `erase`, un `rehash` ou un changement de stratégie.
- `getAll`, `getRange` et les filtres renvoient des vecteurs **par valeur**, indépendants du stockage.
- `StorageManager::changeStrategy` construit le nouveau stockage avant de remplacer l'ancien. Aucun itérateur sur l'ancien stockage n'est conservé.
