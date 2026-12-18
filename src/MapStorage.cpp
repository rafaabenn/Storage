#include "MapStorage.h"
#include <stdexcept>

// Ajouter un capteur
void MapStorage::add(const Sensor& sensor) {

    //emplace() - ajoute une paire cle-valeur dans la map, si l id existe deja l insertion echoue
    auto result = sensors.emplace(sensor.getId(), sensor);

    if (!result.second) {
        throw std::runtime_error("ID deja existant !");
    }
}

// Rechercher un capteur
std::optional<Sensor> MapStorage::find(int id) const {

    //find() - recherche un elem par sa cle, si le resultat est egal a sensors.end(), l elem n existe pas
    auto it = sensors.find(id);

    if (it != sensors.end()) {
        return it->second;
    }

    return std::nullopt;
}

// Modifier un capteur
bool MapStorage::update(int id, const Sensor& sensor) {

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
bool MapStorage::remove(int id) {

    //erase() - supprime l elem corresp a cet id
    return sensors.erase(id) > 0;
}

// Récupérer tous les capteurs
std::vector<Sensor> MapStorage::getAll() const {

    std::vector<Sensor> result;

    for (const auto& pair : sensors) {
        result.push_back(pair.second);
    }

    return result;
}

// Recherche par intervalle d'ID
std::vector<Sensor> MapStorage::getRange(int minId, int maxId) const {

    std::vector<Sensor> result;

    //lower_bound() - retourne un iterateur vers le premier element dont la cle est sup ou egale a minId
    for (auto it = sensors.lower_bound(minId);
         it != sensors.end() && it->first <= maxId;
         ++it) {

        result.push_back(it->second);
    }

    return result;
}

// Vider le stockage
void MapStorage::clear() {

    sensors.clear();
}