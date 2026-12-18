/*
cette première version mesure les insertions et suppressions uniquement. 
findCount reste à zéro, 
car la fonction find() n'incrémente pas encore le compteur.
*/

#include "InstrumentedStorage.h"
#include <iostream>
#include <utility>

InstrumentedStorage::InstrumentedStorage(std::unique_ptr<IStorage> storage)
    : innerStorage(std::move(storage)) {
}

void InstrumentedStorage::add(const Sensor& sensor) {

    auto start = std::chrono::steady_clock::now();

    innerStorage->add(sensor);

    auto end = std::chrono::steady_clock::now();

    addCount++;

    totalTimeMs +=
        std::chrono::duration<double, std::milli>(end - start).count();
}

std::optional<Sensor> InstrumentedStorage::find(int id) const {
    return innerStorage->find(id);
}

bool InstrumentedStorage::update(int id, const Sensor& sensor) {
    return innerStorage->update(id, sensor);
}

bool InstrumentedStorage::remove(int id) {

    auto start = std::chrono::steady_clock::now();

    bool result = innerStorage->remove(id);

    auto end = std::chrono::steady_clock::now();

    removeCount++;

    totalTimeMs +=
        std::chrono::duration<double, std::milli>(end - start).count();

    return result;
}

std::vector<Sensor> InstrumentedStorage::getAll() const {
    return innerStorage->getAll();
}

std::vector<Sensor> InstrumentedStorage::getRange(int minId, int maxId) const {
    return innerStorage->getRange(minId, maxId);
}

void InstrumentedStorage::clear() {
    innerStorage->clear();
}

void InstrumentedStorage::displayStatistics() const {

    std::cout << "\n--- Instrumentation ---\n";

    std::cout << "Nombre d'ajouts : " << addCount << '\n';
    std::cout << "Nombre de recherches : " << findCount << '\n';
    std::cout << "Nombre de suppressions : " << removeCount << '\n';

    std::cout << "Temps total mesure : "
              << totalTimeMs << " ms\n";
}