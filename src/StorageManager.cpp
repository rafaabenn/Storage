#include "StorageManager.h"
#include "StorageFactory.h"
#include <stdexcept>

StorageManager::StorageManager(StorageType type) {
    storage = StorageFactory::create(type);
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

    // 1. Récupérer les données actuelles
    auto sensors = storage->getAll();

    // 2. Créer le nouveau stockage
    auto newStorage = StorageFactory::create(newType);

    // 3. Copier les données dans le nouveau stockage
    for (const auto& sensor : sensors) {
        newStorage->add(sensor);
    }

    // 4. Remplacer l'ancien stockage
    storage = std::move(newStorage);
}