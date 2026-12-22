/*
chaque operation prinicpale suit trois etape : 
1. on enregistre l'heure de depart
2. on execute l'operation sur le vrai stockage
3. on enregistre l'heure de fin et on met a jour les compteurs
*/


#include "InstrumentedStorage.h"

#include <iostream>
#include <chrono>
#include <stdexcept>

using namespace std::chrono;

InstrumentedStorage::InstrumentedStorage(std::unique_ptr<IStorage> storage)
    : innerStorage(std::move(storage)) {

    if (!innerStorage) {
        throw std::invalid_argument("Le stockage ne peut pas etre null.");
    }
}

// CHANGEMENT DU STOCKAGE INTERNE (les compteurs sont conserves)
void InstrumentedStorage::setInnerStorage(std::unique_ptr<IStorage> storage) {
    if (!storage) {
        throw std::invalid_argument("Le stockage ne peut pas etre null.");
    }
    innerStorage = std::move(storage);
}

// AJOUT
void InstrumentedStorage::add(const Sensor& sensor) {
    auto start = steady_clock::now();

    innerStorage->add(sensor);

    auto end = steady_clock::now();

    addCount++;
    totalTimeMs += duration<double, std::milli>(end - start).count();
}

// RECHERCHE
std::optional<Sensor> InstrumentedStorage::find(int id) const {
    auto start = steady_clock::now();

    auto result = innerStorage->find(id);

    auto end = steady_clock::now();

    findCount++;
    totalTimeMs += duration<double, std::milli>(end - start).count();

    return result;
}

// MODIFICATION
bool InstrumentedStorage::update(int id, const Sensor& sensor) {
    auto start = steady_clock::now();

    bool result = innerStorage->update(id, sensor);

    auto end = steady_clock::now();

    updateCount++;
    totalTimeMs += duration<double, std::milli>(end - start).count();

    return result;
}

// SUPPRESSION
bool InstrumentedStorage::remove(int id) {
    auto start = steady_clock::now();

    bool result = innerStorage->remove(id);

    auto end = steady_clock::now();

    removeCount++;
    totalTimeMs += duration<double, std::milli>(end - start).count();

    return result;
}

// AFFICHAGE DE TOUS LES CAPTEURS
std::vector<Sensor> InstrumentedStorage::getAll() const {
    return innerStorage->getAll();
}

// RECHERCHE PAR INTERVALLE
std::vector<Sensor> InstrumentedStorage::getRange(int minId, int maxId) const {
    auto start = steady_clock::now();

    auto result = innerStorage->getRange(minId, maxId);

    auto end = steady_clock::now();

    rangeCount++;
    double elapsed = duration<double, std::milli>(end - start).count();
    rangeTimeMs += elapsed;
    totalTimeMs += elapsed;

    return result;
}

// VIDER LE STOCKAGE
void InstrumentedStorage::clear() {
    innerStorage->clear();
}

// FILTRAGE PAR TYPE
std::vector<Sensor> InstrumentedStorage::filterByType(const std::string& type) const {
    return innerStorage->filterByType(type);
}

// FILTRAGE PAR ETAT
std::vector<Sensor> InstrumentedStorage::filterByStatus(bool active) const {
    return innerStorage->filterByStatus(active);
}

// FILTRAGE PAR EMPLACEMENT
std::vector<Sensor> InstrumentedStorage::filterByLocation(const std::string& location) const {
    return innerStorage->filterByLocation(location);
}

// STATISTIQUES DU STOCKAGE
StorageStats InstrumentedStorage::getStatistics() const {
    return innerStorage->getStatistics();
}

// AFFICHER LES STATISTIQUES DU DECORATOR
void InstrumentedStorage::displayStatistics() const {
    std::cout << "\n===== STATISTIQUES DU DECORATOR =====\n";
    std::cout << "Nombre d'ajouts : " << addCount << '\n';
    std::cout << "Nombre de recherches : " << findCount << '\n';
    std::cout << "Nombre de modifications : " << updateCount << '\n';
    std::cout << "Nombre de suppressions : " << removeCount << '\n';
    std::cout << "Nombre de recherches par intervalle : " << rangeCount
              << " (" << rangeTimeMs << " ms)\n";
    std::cout << "Temps total : " << totalTimeMs << " ms\n";
}
