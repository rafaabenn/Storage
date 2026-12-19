# Sensor Storage Engine

## Description

**Sensor Storage Engine** est un moteur de stockage en mémoire développé en C++20 pour la gestion de données de capteurs.

Le projet permet d'ajouter, rechercher, modifier, supprimer et parcourir des capteurs. Il propose deux stratégies de stockage différentes afin de comparer leurs performances :

- **MapStorage** : utilise `std::map` pour stocker les capteurs avec des identifiants ordonnés.
- **HashStorage** : utilise `std::unordered_map` pour optimiser les opérations d'accès par identifiant.

Le projet met également en pratique plusieurs patrons de conception (Design Patterns).

## Objectifs du projet

- Développer un moteur de stockage en mémoire.
- Comparer les performances de `std::map` et `std::unordered_map`.
- Appliquer les patrons de conception Strategy, Factory, Facade et Decorator.
- Mesurer les performances avec différentes tailles de données.
- Étudier le coût de l'instrumentation sur les opérations de stockage.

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

- [x] Gestion des capteurs (ajout, recherche, modification et suppression).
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

### Avec CMake

```bash
cmake -S . -B build
cmake --build build
```

### Exécution

Sous Windows :

```powershell
.\build\Debug\SensorStorage.exe
```

Le chemin exact de l'exécutable dépend de la configuration du générateur CMake.

## Benchmarks

Les performances sont évaluées avec deux implémentations :

- MapStorage
- HashStorage

Les tests utilisent trois tailles de données :

- 1 000 capteurs
- 10 000 capteurs
- 100 000 capteurs

Les opérations mesurées sont :

1. Insertion
2. Recherche exacte
3. Suppression
4. Parcours complet
5. Recherche par intervalle
6. Coût du Decorator avec et sans instrumentation

Chaque test est répété cinq fois afin de calculer un temps moyen d'exécution.

## État du projet

Le moteur de stockage et les benchmarks sont implémentés. Les tests fonctionnels, la validation mémoire et la documentation technique restent à finaliser.

## Auteur
BENNOUR Rafaa
Projet académique – C++20  
FST Mohammedia