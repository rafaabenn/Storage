#include "HashStorage.h"
#include <stdexcept>
#include <algorithm>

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

// Récupérer tous les capteurs dans l'ordre croissant des IDs
std::vector<Sensor> HashStorage::getAll() const {

    std::vector<Sensor> result;

    for (const auto& pair : sensors) {
        result.push_back(pair.second);
    }

    // Trier les capteurs par ID croissant
    std::sort(result.begin(), result.end(),
        [](const Sensor& a, const Sensor& b) {
            return a.getId() < b.getId();
        });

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

    // unordered_map ne garantit aucun ordre : on trie pour renvoyer
    // le meme resultat que MapStorage (ID croissants)
    std::sort(result.begin(), result.end(),
        [](const Sensor& a, const Sensor& b) {
            return a.getId() < b.getId();
        });

    return result;
}

// Vider le stockage
void HashStorage::clear() {

    sensors.clear();
}

//filtrer par type
std::vector<Sensor> HashStorage::filterByType(
    const std::string& type) const {

    std::vector<Sensor> result;

    for (const auto& pair : sensors) {

        if (pair.second.getType() == type) {
            result.push_back(pair.second);
        }
    }

    return result;
}

//filtrer par statut
std::vector<Sensor> HashStorage::filterByStatus(
    bool active) const {

    std::vector<Sensor> result;

    for (const auto& pair : sensors) {

        if (pair.second.isActive() == active) {
            result.push_back(pair.second);
        }
    }

    return result;
}

//filtrer par localisation
std::vector<Sensor> HashStorage::filterByLocation(
    const std::string& location) const {

    std::vector<Sensor> result;

    for (const auto& pair : sensors) {

        if (pair.second.getLocation() == location) {
            result.push_back(pair.second);
        }
    }

    return result;
}

//calculer les statistiques
// on parcourt tous les capteurs, on compte les actifs et les inactifs, puis on additionne leurs valeurs pour calculer la moyenne.
StorageStats HashStorage::getStatistics() const {

    StorageStats stats;

    double sum = 0.0;

    for (const auto& pair : sensors) {

        const Sensor& sensor = pair.second;

        stats.totalSensors++;

        if (sensor.isActive()) {
            stats.activeSensors++;
        }
        else {
            stats.inactiveSensors++;
        }

        sum += sensor.getValue();
    }

    if (stats.totalSensors > 0) {
        stats.averageValue = sum / stats.totalSensors;
    }

    return stats;
}