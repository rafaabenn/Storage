#include "HashStorage.h"
#include <stdexcept>

// Ajouter un capteur
void HashStorage::add(const Sensor& sensor) {

    auto result = sensors.emplace(sensor.getId(), sensor);

    if (!result.second) {
        throw std::runtime_error("ID deja existant !");
    }
}

// Rechercher un capteur
std::optional<Sensor> HashStorage::find(int id) const {

    auto it = sensors.find(id);

    if (it != sensors.end()) {
        return it->second;
    }

    return std::nullopt;
}

// Modifier un capteur
bool HashStorage::update(int id, const Sensor& sensor) {

    auto it = sensors.find(id);

    if (it == sensors.end()) {
        return false;
    }

    if (sensor.getId() != id) {
        throw std::invalid_argument("Les IDs doivent correspondre !");
    }

    it->second = sensor;

    return true;
}

// Supprimer un capteur
bool HashStorage::remove(int id) {

    return sensors.erase(id) > 0;
}

// Récupérer tous les capteurs
std::vector<Sensor> HashStorage::getAll() const {

    std::vector<Sensor> result;

    for (const auto& pair : sensors) {
        result.push_back(pair.second);
    }

    return result;
}

// Recherche par intervalle
std::vector<Sensor> HashStorage::getRange(int minId, int maxId) const {

    std::vector<Sensor> result;

    for (const auto& pair : sensors) {

        if (pair.first >= minId && pair.first <= maxId) {
            result.push_back(pair.second);
        }
    }

    return result;
}

// Vider le stockage
void HashStorage::clear() {

    sensors.clear();
}