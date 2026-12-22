// Tests fonctionnels du moteur de stockage.
// La numerotation T01..T10 suit le cahier des charges (section 8).
//
// T09 (AddressSanitizer) : ce meme executable est compile avec
// -fsanitize=address (cible CMake "tests_asan", voir README).
// Toute fuite ou acces memoire invalide fait echouer l'execution.

#include "Sensor.h"
#include "IStorage.h"
#include "MapStorage.h"
#include "HashStorage.h"
#include "InstrumentedStorage.h"
#include "StorageFactory.h"
#include "StorageManager.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

int passed = 0;
int failed = 0;

// Affiche le resultat de chaque verification
void check(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << std::endl;
        passed++;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
        failed++;
    }
}

// Verifie qu'une operation leve une exception du type attendu
template <typename Exception, typename Function>
bool throwsException(Function operation) {
    try {
        operation();
    }
    catch (const Exception&) {
        return true;
    }
    catch (...) {
        return false;
    }
    return false;
}

Sensor createSensor(int id,
                    const std::string& name,
                    const std::string& location,
                    const std::string& type,
                    double value,
                    bool active) {
    return Sensor(id, name, location, type, value, 1000, active);
}

// Trois capteurs de reference
void prepareStorage(IStorage& storage) {
    storage.clear();
    storage.add(createSensor(1, "Sensor A", "Laboratory", "Temperature", 10.0, true));
    storage.add(createSensor(2, "Sensor B", "Factory", "Pressure", 20.0, false));
    storage.add(createSensor(3, "Sensor C", "Laboratory", "Temperature", 30.0, true));
}

bool sortedById(const std::vector<Sensor>& sensors) {
    for (std::size_t i = 1; i < sensors.size(); ++i) {
        if (sensors[i - 1].getId() >= sensors[i].getId())
            return false;
    }
    return true;
}

// ====================== TESTS PAR STRATEGIE ======================

void runStorageTests(const std::string& storageName, IStorage& storage) {

    std::cout << "\n====================================\n";
    std::cout << "TESTS : " << storageName << std::endl;
    std::cout << "====================================\n";

    // T01 : Insertion et recherche
    prepareStorage(storage);
    auto found = storage.find(2);
    check(storage.getAll().size() == 3 &&
          found.has_value() &&
          found->getName() == "Sensor B" &&
          found->getLocation() == "Factory" &&
          found->getValue() == 20.0,
          "T01 - Insertion et recherche");

    // T02 : Identifiant deja existant
    prepareStorage(storage);
    bool duplicateRejected = throwsException<std::runtime_error>([&]() {
        storage.add(createSensor(1, "Doublon", "Lab", "Humidity", 99.0, false));
    });
    auto original = storage.find(1);
    check(duplicateRejected &&
          storage.getAll().size() == 3 &&
          original.has_value() && original->getName() == "Sensor A",
          "T02 - Identifiant deja existant refuse, capteur d'origine conserve");

    // T03 : Modification et suppression
    prepareStorage(storage);
    bool updated = storage.update(
        1, createSensor(1, "Sensor A Updated", "Laboratory", "Temperature", 50.0, false));
    auto updatedSensor = storage.find(1);
    bool removed = storage.remove(2);
    check(updated &&
          updatedSensor.has_value() &&
          updatedSensor->getName() == "Sensor A Updated" &&
          updatedSensor->getValue() == 50.0 &&
          !updatedSensor->isActive() &&
          removed && !storage.find(2).has_value() &&
          storage.getAll().size() == 2,
          "T03 - Modification et suppression");

    // T04 : Cle inexistante
    prepareStorage(storage);
    check(!storage.find(999).has_value() &&
          !storage.update(999, createSensor(999, "X", "Y", "Z", 1.0, true)) &&
          !storage.remove(999) &&
          storage.getAll().size() == 3,
          "T04 - Cle inexistante (find, update, remove)");

    // T05 : Intervalle vide
    prepareStorage(storage);
    auto fullRange = storage.getRange(1, 3);
    check(storage.getRange(10, 20).empty() &&
          storage.getRange(3, 1).empty() &&
          fullRange.size() == 3 && sortedById(fullRange),
          "T05 - Intervalle vide, bornes inversees, resultat trie");

    // T06 : Filtrage et statistiques
    prepareStorage(storage);
    StorageStats stats = storage.getStatistics();
    check(storage.filterByType("Temperature").size() == 2 &&
          storage.filterByStatus(true).size() == 2 &&
          storage.filterByStatus(false).size() == 1 &&
          storage.filterByLocation("Laboratory").size() == 2 &&
          storage.filterByType("Inconnu").empty() &&
          stats.totalSensors == 3 &&
          stats.activeSensors == 2 &&
          stats.inactiveSensors == 1 &&
          std::abs(stats.averageValue - 20.0) < 0.001,
          "T06 - Filtrage et statistiques");

    // T08 : Gestion des exceptions (le stockage reste coherent)
    prepareStorage(storage);
    bool mismatchRejected = throwsException<std::invalid_argument>([&]() {
        storage.update(1, createSensor(2, "Mauvais ID", "Lab", "Temperature", 0.0, true));
    });
    auto unchanged = storage.find(1);
    check(mismatchRejected &&
          unchanged.has_value() && unchanged->getName() == "Sensor A" &&
          storage.getAll().size() == 3,
          "T08 - Modification avec ID incoherent refusee, stockage inchange");

    // Reinitialisation (F10)
    prepareStorage(storage);
    storage.clear();
    check(storage.getAll().empty() && storage.getStatistics().totalSensors == 0,
          "F10 - Reinitialisation du stockage");
}

// ====================== T07 : CHANGEMENT DE STRATEGIE ======================

void testStrategyChange() {

    std::cout << "\n====================================\n";
    std::cout << "T07 : CHANGEMENT DE STRATEGIE\n";
    std::cout << "====================================\n";

    StorageManager manager(StorageType::MAP);
    manager.addSensor(createSensor(1, "Sensor A", "Laboratory", "Temperature", 10.0, true));
    manager.addSensor(createSensor(2, "Sensor B", "Factory", "Pressure", 20.0, false));
    manager.addSensor(createSensor(3, "Sensor C", "Laboratory", "Temperature", 30.0, true));

    manager.changeStrategy(StorageType::HASH);
    auto sensor = manager.findSensor(2);
    check(manager.getAllSensors().size() == 3 &&
          sensor.has_value() && sensor->getName() == "Sensor B",
          "T07 - MAP vers HASH sans perte de donnees");

    manager.changeStrategy(StorageType::MAP);
    check(manager.getAllSensors().size() == 3 &&
          manager.getStatistics().activeSensors == 2,
          "T07 - HASH vers MAP sans perte de donnees");

    manager.enableInstrumentation();
    manager.changeStrategy(StorageType::HASH);
    check(manager.getAllSensors().size() == 3 &&
          manager.findSensor(3).has_value(),
          "T07 - Changement de strategie avec instrumentation active");
}

// ====================== T08 : DONNEES INVALIDES ======================

void testValidation() {

    std::cout << "\n====================================\n";
    std::cout << "T08 : VALIDATION DES DONNEES\n";
    std::cout << "====================================\n";

    using std::invalid_argument;
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double inf = std::numeric_limits<double>::infinity();

    check(throwsException<invalid_argument>([] { Sensor(0, "N", "L", "T", 1.0, 0, true); }) &&
          throwsException<invalid_argument>([] { Sensor(-5, "N", "L", "T", 1.0, 0, true); }),
          "T08 - ID nul ou negatif refuse");

    check(throwsException<invalid_argument>([] { Sensor(1, "", "L", "T", 1.0, 0, true); }) &&
          throwsException<invalid_argument>([] { Sensor(1, "N", "   ", "T", 1.0, 0, true); }) &&
          throwsException<invalid_argument>([] { Sensor(1, "N", "L", "", 1.0, 0, true); }),
          "T08 - Nom, localisation ou type vide refuse");

    check(throwsException<invalid_argument>([&] { Sensor(1, "N", "L", "T", nan, 0, true); }) &&
          throwsException<invalid_argument>([&] { Sensor(1, "N", "L", "T", inf, 0, true); }),
          "T08 - Valeur NaN ou infinie refusee");

    check(throwsException<invalid_argument>([] { Sensor(1, "N", "L", "T", 1.0, -1, true); }),
          "T08 - Timestamp negatif refuse");

    // Un setter invalide ne modifie pas le capteur
    Sensor sensor = createSensor(1, "Sensor A", "Lab", "Temperature", 10.0, true);
    bool setterRejected = throwsException<invalid_argument>([&] { sensor.setValue(nan); }) &&
                          throwsException<invalid_argument>([&] { sensor.setName(""); });
    check(setterRejected && sensor.getValue() == 10.0 && sensor.getName() == "Sensor A",
          "T08 - Setter invalide refuse, capteur inchange");
}

// ====================== T10 : VERIFICATION DES BENCHMARKS ======================
// Le benchmark mesure les memes operations sur des collections de grande taille.
// On verifie ici que ces operations donnent des resultats corrects et identiques
// pour les deux strategies, avec et sans Decorator : les temps mesures
// portent donc bien sur un travail equivalent.

void testBenchmarkResults() {

    std::cout << "\n====================================\n";
    std::cout << "T10 : VERIFICATION DES BENCHMARKS\n";
    std::cout << "====================================\n";

    const int n = 10000;

    struct Config {
        std::string name;
        std::unique_ptr<IStorage> storage;
    };

    std::vector<Config> configs;
    configs.push_back({"MapStorage", StorageFactory::create(StorageType::MAP)});
    configs.push_back({"HashStorage", StorageFactory::create(StorageType::HASH)});
    configs.push_back({"MapStorage + Decorator",
        std::make_unique<InstrumentedStorage>(StorageFactory::create(StorageType::MAP))});
    configs.push_back({"HashStorage + Decorator",
        std::make_unique<InstrumentedStorage>(StorageFactory::create(StorageType::HASH))});

    for (auto& config : configs) {
        IStorage& storage = *config.storage;

        for (int id = 1; id <= n; ++id) {
            storage.add(Sensor(id, "Sensor_" + std::to_string(id),
                               "Location_" + std::to_string(id % 10),
                               "Temperature", 20.0 + (id % 100), id, true));
        }

        int foundCount = 0;
        for (int id = 1; id <= n; ++id) {
            if (storage.find(id).has_value())
                ++foundCount;
        }

        auto all = storage.getAll();
        auto range = storage.getRange(100, 199);

        int removedCount = 0;
        for (int id = 1; id <= n; ++id) {
            if (storage.remove(id))
                ++removedCount;
        }

        check(foundCount == n &&
              all.size() == static_cast<std::size_t>(n) && sortedById(all) &&
              range.size() == 100 && range.front().getId() == 100 &&
              range.back().getId() == 199 &&
              removedCount == n && storage.getAll().empty(),
              "T10 - Resultats du benchmark corrects : " + config.name);
    }
}

// ====================== MAIN ======================

int main() {

    std::cout << "\n====================================\n";
    std::cout << " SENSOR STORAGE ENGINE - TESTS\n";
    std::cout << "====================================\n";

    MapStorage mapStorage;
    HashStorage hashStorage;
    InstrumentedStorage instrumented(std::make_unique<MapStorage>());

    runStorageTests("MapStorage", mapStorage);
    runStorageTests("HashStorage", hashStorage);
    runStorageTests("InstrumentedStorage (Decorator sur MapStorage)", instrumented);

    testStrategyChange();
    testValidation();
    testBenchmarkResults();

    std::cout << "\n====================================\n";
    std::cout << "           RESULTATS\n";
    std::cout << "====================================\n";

    std::cout << "Tests reussis : " << passed << std::endl;
    std::cout << "Tests echoues : " << failed << std::endl;
    std::cout << "Total         : " << passed + failed << std::endl;

    if (failed == 0) {
        std::cout << "\nTOUS LES TESTS SONT REUSSIS !\n";
    } else {
        std::cout << "\nCERTAINS TESTS ONT ECHOUE.\n";
    }

    return failed == 0 ? 0 : 1;
}
