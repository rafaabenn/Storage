//std::map<int, Sensor>
/*
- Les identifiants sont automatiquement ordonnés.
- La recherche est généralement en O(log n).
- L'insertion est en O(log n).
- La recherche par intervalle est efficace.
*/
#ifndef MAPSTORAGE_H
#define MAPSTORAGE_H

#include "IStorage.h"
#include <map>

class MapStorage : public IStorage {

private:
    std::map<int, Sensor> sensors;

public:
    void add(const Sensor& sensor) override;

    std::optional<Sensor> find(int id) const override;

    bool update(int id, const Sensor& sensor) override;

    bool remove(int id) override;

    std::vector<Sensor> getAll() const override;

    std::vector<Sensor> getRange(int minId, int maxId) const override;

    void clear() override;
    
    std::vector<Sensor> filterByType(
    const std::string& type) const override;

    std::vector<Sensor> filterByStatus(
        bool active) const override;

    std::vector<Sensor> filterByLocation(
        const std::string& location) const override;

    StorageStats getStatistics() const override;
};

#endif