//Cette classe correspond au Design Pattern Decorator.
//Elle enveloppe un objet qui implémente IStorage.
//son role est de mesurer :
/*
- Le nombre d'opérations.
- Le temps d'exécution.
- Les performances des différentes opérations.
*/
//L'avantage est que nous pouvons ajouter cette instrumentation sans modifier MapStorage ou HashStorage.

/*
deux responsabilités :
- Gérer les données.
- Mesurer les performances.
Le pattern Decorator permet d'ajouter ces fonctionnalités sans modifier les classes originales.

InstrumentedStorage reçoit les opérations, mesure leur durée, puis les transmet au véritable stockage.
*/

#ifndef INSTRUMENTEDSTORAGE_H
#define INSTRUMENTEDSTORAGE_H

#include "IStorage.h"
#include <memory>
#include <chrono>

class InstrumentedStorage : public IStorage {

private:
    std::unique_ptr<IStorage> innerStorage;

    std::size_t addCount = 0;
    std::size_t findCount = 0;
    std::size_t removeCount = 0;

    double totalTimeMs = 0.0;

public:

    explicit InstrumentedStorage(std::unique_ptr<IStorage> storage);

    void add(const Sensor& sensor) override;

    std::optional<Sensor> find(int id) const override;

    bool update(int id, const Sensor& sensor) override;

    bool remove(int id) override;

    std::vector<Sensor> getAll() const override;

    std::vector<Sensor> getRange(int minId, int maxId) const override;

    void clear() override;

    void displayStatistics() const;
};

#endif