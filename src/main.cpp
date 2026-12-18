#include <iostream>
#include "../include/MapStorage.h"

int main() {

    MapStorage storage;

    // Création des capteurs
    Sensor s1(1, "Temp1", "Laboratoire", "Temperature",
              25.5, 1797500000, true);

    Sensor s2(5, "Humidity1", "Bureau", "Humidity",
              60.0, 1797500100, true);

    Sensor s3(8, "Pressure1", "Usine", "Pressure",
              1013.0, 1797500200, false);

    // Ajout
    storage.add(s1);
    storage.add(s2);
    storage.add(s3);

    // Affichage
    std::cout << "Liste des capteurs :" << std::endl;

    for (const auto& sensor : storage.getAll()) {
        std::cout << "ID : " << sensor.getId()
                  << " | Nom : " << sensor.getName()
                  << " | Valeur : " << sensor.getValue()
                  << std::endl;
    }

    // Recherche
    auto result = storage.find(5);

    if (result) {
        std::cout << "\nCapteur trouve : "
                  << result->getName() << std::endl;
    }

    // Suppression
    storage.remove(8);

    std::cout << "\nNombre de capteurs apres suppression : "
              << storage.getAll().size() << std::endl;

    return 0;
}