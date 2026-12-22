#include "StorageManager.h"
#include "StorageFactory.h"
#include <stdexcept>
#include "InstrumentedStorage.h"
#include <iostream>

StorageManager::StorageManager(StorageType type) : currentType(type) {
    storage = StorageFactory::create(type);
}

std::string StorageManager::getStrategyName() const {
    std::string name = (currentType == StorageType::MAP)
        ? "MapStorage (std::map)"
        : "HashStorage (std::unordered_map)";
    if (instrumentationEnabled)
        name += " + Instrumentation";
    return name;
}

void StorageManager::addSensor(const Sensor& sensor) {
    storage->add(sensor);
}

std::optional<Sensor> StorageManager::findSensor(int id) const {
    return storage->find(id);
}

bool StorageManager::updateSensor(int id, const Sensor& sensor) {
    return storage->update(id, sensor);
}

bool StorageManager::removeSensor(int id) {
    return storage->remove(id);
}

std::vector<Sensor> StorageManager::getAllSensors() const {
    return storage->getAll();
}

std::vector<Sensor> StorageManager::getSensorsInRange(int minId, int maxId) const {
    return storage->getRange(minId, maxId);
}

void StorageManager::clear() {
    storage->clear();
}


//changer de strategie sans perdre les donnees
void StorageManager::changeStrategy(StorageType newType) {

    auto sensors = storage->getAll();

    auto newStorage = StorageFactory::create(newType);

    for (const auto& sensor : sensors) {
        newStorage->add(sensor);
    }

    if (instrumentationEnabled) {
        // on garde le meme Decorator pour ne pas perdre ses compteurs
        auto* instrumented = dynamic_cast<InstrumentedStorage*>(storage.get());
        instrumented->setInnerStorage(std::move(newStorage));
    }
    else {
        storage = std::move(newStorage);
    }
    currentType = newType;
}

std::vector<Sensor> StorageManager::filterByType(
    const std::string& type) const {

    return storage->filterByType(type);
}

std::vector<Sensor> StorageManager::filterByStatus(
    bool active) const {

    return storage->filterByStatus(active);
}

std::vector<Sensor> StorageManager::filterByLocation(
    const std::string& location) const {

    return storage->filterByLocation(location);
}

StorageStats StorageManager::getStatistics() const {

    return storage->getStatistics();
}

void StorageManager::enableInstrumentation() {
    if (instrumentationEnabled) {
        std::cout << "Instrumentation deja activee.\n";
        return;
    }

    storage = std::make_unique<InstrumentedStorage>(std::move(storage));

    instrumentationEnabled = true;

    std::cout << "Instrumentation activee avec succes.\n";
}

void StorageManager::displayInstrumentationStatistics() const {
    const auto* instrumented =
        dynamic_cast<const InstrumentedStorage*>(storage.get());

    if (instrumented) {
        instrumented->displayStatistics();
    } else {
        std::cout << "Instrumentation non activee.\n";
    }
}