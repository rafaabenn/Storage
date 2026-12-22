//innerStorage contient le veritable stockage MapStorage ou HashStorage
//mutable : permet de modifier les compteurs dans les methodes const comme find()

#ifndef INSTRUMENTEDSTORAGE_H
#define INSTRUMENTEDSTORAGE_H

#include "IStorage.h"

#include <memory>
#include <cstddef>

class InstrumentedStorage : public IStorage {
private:
    std::unique_ptr<IStorage> innerStorage;

    mutable std::size_t addCount = 0;
    mutable std::size_t findCount = 0;
    mutable std::size_t removeCount = 0;
    mutable std::size_t updateCount = 0;
    mutable std::size_t rangeCount = 0;
    mutable double rangeTimeMs = 0.0;

    mutable double totalTimeMs = 0.0;

public:
    explicit InstrumentedStorage(std::unique_ptr<IStorage> storage);

    void add(const Sensor& sensor) override;

    std::optional<Sensor> find(int id) const override;

    bool update(int id, const Sensor& sensor) override;

    bool remove(int id) override;

    std::vector<Sensor> getAll() const override;

    std::vector<Sensor> getRange(int minId, int maxId) const override;

    void clear() override;

    std::vector<Sensor> filterByType(const std::string& type) const override;

    std::vector<Sensor> filterByStatus(bool active) const override;

    std::vector<Sensor> filterByLocation(const std::string& location) const override;

    StorageStats getStatistics() const override;

    void displayStatistics() const;

    // Remplace le stockage interne (changement de strategie) en gardant les compteurs
    void setInnerStorage(std::unique_ptr<IStorage> storage);

};

#endif