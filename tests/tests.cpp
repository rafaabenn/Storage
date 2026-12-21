#include "Sensor.h"
#include "IStorage.h"
#include "MapStorage.h"
#include "HashStorage.h"
#include "StorageManager.h"

#include <iostream>
#include <stdexcept>
#include <cmath>
#include <string>

int passed = 0;
int failed = 0;

// Fonction pour afficher le résultat de chaque test
void check(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << std::endl;
        passed++;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
        failed++;
    }
}

// Création d'un capteur pour les tests
Sensor createSensor(
    int id,
    const std::string& name,
    const std::string& location,
    const std::string& type,
    double value,
    bool active
) {
    return Sensor(id, name, location, type, value, 1000, active);
}

// Préparation de trois capteurs
void prepareStorage(IStorage& storage) {
    storage.clear();

    storage.add(createSensor(1, "Sensor A", "Laboratory",
                             "Temperature", 10.0, true));

    storage.add(createSensor(2, "Sensor B", "Factory",
                             "Pressure", 20.0, false));

    storage.add(createSensor(3, "Sensor C", "Laboratory",
                             "Temperature", 30.0, true));
}

// Tests communs à MapStorage et HashStorage
void runStorageTests(const std::string& storageName, IStorage& storage) {

    std::cout << "\n====================================\n";
    std::cout << "TESTS : " << storageName << std::endl;
    std::cout << "====================================\n";

    // T01 : Ajout de deux capteurs avec le même ID
    storage.clear();

    bool duplicateException = false;

    try {
        storage.add(createSensor(1, "Sensor A", "Lab",
                                 "Temperature", 10.0, true));

        storage.add(createSensor(1, "Sensor B", "Factory",
                                 "Pressure", 20.0, false));
    }
    catch (const std::exception&) {
        duplicateException = true;
    }

    check(duplicateException, "T01 - Refus des ID dupliques");

    // T02 : Modification d'un capteur
    prepareStorage(storage);

    bool updated = storage.update(
        1,
        createSensor(1, "Sensor A Updated", "Laboratory",
                     "Temperature", 50.0, false)
    );

    auto updatedSensor = storage.find(1);

    check(
        updated &&
        updatedSensor.has_value() &&
        updatedSensor->getName() == "Sensor A Updated" &&
        updatedSensor->getValue() == 50.0 &&
        !updatedSensor->isActive(),
        "T02 - Modification d'un capteur"
    );

    // T03 : Suppression d'un capteur
    prepareStorage(storage);

    bool removed = storage.remove(2);

    check(
        removed && !storage.find(2).has_value(),
        "T03 - Suppression d'un capteur"
    );

    // T04 : Recherche d'un ID inexistant
    prepareStorage(storage);

    check(
        !storage.find(999).has_value(),
        "T04 - Recherche d'un ID inexistant"
    );

    // T05 : Recherche avec un intervalle vide
    prepareStorage(storage);

    auto emptyRange = storage.getRange(10, 20);

    check(
        emptyRange.empty(),
        "T05 - Recherche avec un intervalle sans resultat"
    );

    // T06 : Filtrage par type, statut et localisation
    prepareStorage(storage);

    auto temperatureSensors = storage.filterByType("Temperature");
    auto activeSensors = storage.filterByStatus(true);
    auto laboratorySensors = storage.filterByLocation("Laboratory");

    check(
        temperatureSensors.size() == 2 &&
        activeSensors.size() == 2 &&
        laboratorySensors.size() == 2,
        "T06 - Filtrage par type, statut et localisation"
    );

    // T07 : Vérification des statistiques
    prepareStorage(storage);

    StorageStats stats = storage.getStatistics();

    check(
        stats.totalSensors == 3 &&
        stats.activeSensors == 2 &&
        stats.inactiveSensors == 1 &&
        std::abs(stats.averageValue - 20.0) < 0.001,
        "T07 - Calcul des statistiques"
    );

    // T09 : Vérification de la gestion des exceptions
    storage.clear();

    bool exceptionHandled = false;

    try {
        storage.add(createSensor(5, "Sensor X", "Lab",
                                 "Temperature", 15.0, true));

        storage.add(createSensor(5, "Sensor Y", "Lab",
                                 "Pressure", 25.0, true));
    }
    catch (const std::exception&) {
        exceptionHandled = true;
    }

    check(
        exceptionHandled && storage.getAll().size() == 1,
        "T09 - Gestion des exceptions"
    );

    // T10 : Vérification générale et vidage du stockage
    prepareStorage(storage);

    auto allSensors = storage.getAll();

    storage.clear();

    check(
        allSensors.size() == 3 &&
        storage.getAll().empty(),
        "T10 - Fonctionnement general et clear()"
    );
}

// T08 : Changement de stratégie sans perte de données
void testStrategyChange() {

    std::cout << "\n====================================\n";
    std::cout << "TEST T08 : CHANGEMENT DE STRATEGIE\n";
    std::cout << "====================================\n";

    StorageManager manager(StorageType::MAP);

    manager.addSensor(createSensor(1, "Sensor A", "Laboratory",
                                   "Temperature", 10.0, true));

    manager.addSensor(createSensor(2, "Sensor B", "Factory",
                                   "Pressure", 20.0, false));

    manager.addSensor(createSensor(3, "Sensor C", "Laboratory",
                                   "Temperature", 30.0, true));

    manager.changeStrategy(StorageType::HASH);

    auto sensors = manager.getAllSensors();

    auto sensor = manager.findSensor(2);

    check(
        sensors.size() == 3 &&
        sensor.has_value() &&
        sensor->getName() == "Sensor B",
        "T08 - Changement MAP vers HASH sans perte de donnees"
    );
}

int main() {

    std::cout << "\n====================================\n";
    std::cout << " SENSOR STORAGE ENGINE - TESTS\n";
    std::cout << "====================================\n";

    MapStorage mapStorage;
    HashStorage hashStorage;

    runStorageTests("MapStorage", mapStorage);
    runStorageTests("HashStorage", hashStorage);

    testStrategyChange();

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