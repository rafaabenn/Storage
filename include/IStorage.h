#ifndef ISTORAGE_H
#define ISTORAGE_H

#include "Sensor.h"
#include "StorageStats.h"
#include <vector>
#include <optional>

class IStorage {
public:

    virtual ~IStorage() = default;

    // Ajouter un capteur
    virtual void add(const Sensor& sensor) = 0;

    // Rechercher un capteur
    virtual std::optional<Sensor> find(int id) const = 0;

    // Modifier un capteur
    virtual bool update(int id, const Sensor& sensor) = 0;

    // Supprimer un capteur
    virtual bool remove(int id) = 0;

    // Récupérer tous les capteurs
    virtual std::vector<Sensor> getAll() const = 0;

    // Rechercher dans un intervalle d'ID
    virtual std::vector<Sensor> getRange(int minId, int maxId) const = 0;

    // Vider le stockage
    virtual void clear() = 0;

    // Filtres
    virtual std::vector<Sensor> filterByType(
        const std::string& type) const = 0;

    virtual std::vector<Sensor> filterByStatus(
        bool active) const = 0;

    virtual std::vector<Sensor> filterByLocation(
        const std::string& location) const = 0;

    // Statistiques
    virtual StorageStats getStatistics() const = 0;
};

#endif