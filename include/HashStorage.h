//std::unordered_map<int, Sensor>
/*
- Les éléments ne sont pas automatiquement ordonnés.
- La recherche moyenne est en O(1).
- L'insertion moyenne est en O(1).
- La recherche par intervalle nécessite généralement de parcourir les éléments.
*/

#ifndef HASHSTORAGE_H
#define HASHSTORAGE_H

#include "IStorage.h"
#include <unordered_map>

class HashStorage : public IStorage {

private:
    std::unordered_map<int, Sensor> sensors;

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