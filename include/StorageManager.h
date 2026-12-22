//Elle permet à l'utilisateur de travailler avec le moteur sans connaître les détails internes du stockage.
/*
StorageManager manager;

manager.addSensor(sensor);

manager.findSensor(101);

manager.removeSensor(101);
*/
//Elle sera également responsable du changement de stratégie sans perte des données.

/*
Son rôle :
- Ajouter un capteur.
- Rechercher un capteur.
- Modifier un capteur.
- Supprimer un capteur.
- Afficher tous les capteurs.
- Changer de stratégie sans perdre les données.
- Gérer les statistiques et les filtres.
C'est le pattern Facade : une interface simple qui cache la complexité interne.
*/

#ifndef STORAGEMANAGER_H
#define STORAGEMANAGER_H

#include "IStorage.h"
#include "StorageTypes.h"
#include <memory>

class StorageManager {

private:
    std::unique_ptr<IStorage> storage; //StorageManager possede un pointeur vers IStorage, mais il peut pointer vers un MapStorage et HashStorage
    StorageType currentType; //strategie actuellement utilisee
    bool instrumentationEnabled = false; //pour memoriser si l instrumentation est activee

public:

    explicit StorageManager(StorageType type);

    void addSensor(const Sensor& sensor);

    std::optional<Sensor> findSensor(int id) const;

    bool updateSensor(int id, const Sensor& sensor);

    bool removeSensor(int id);

    std::vector<Sensor> getAllSensors() const;

    std::vector<Sensor> getSensorsInRange(int minId, int maxId) const;

    void clear();

    void changeStrategy(StorageType newType);

    std::string getStrategyName() const;

    std::vector<Sensor> filterByType(
    const std::string& type) const;

    std::vector<Sensor> filterByStatus(
        bool active) const;

    std::vector<Sensor> filterByLocation(
        const std::string& location) const;

    StorageStats getStatistics() const;

    void enableInstrumentation();

    void displayInstrumentationStatistics() const;

};

#endif