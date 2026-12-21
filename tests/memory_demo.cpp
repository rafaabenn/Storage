#include "Sensor.h"

#include <iostream>
#include <memory>

int main() {

    std::cout << "===== DEMONSTRATION SHARED_PTR =====\n";

    // Création d'un capteur avec shared_ptr
    std::shared_ptr<Sensor> sensor1 =
        std::make_shared<Sensor>(
            1,
            "Temperature Sensor",
            "Laboratory",
            "Temperature",
            25.5,
            1000,
            true
        );

    std::cout << "Nombre de proprietaires : "
              << sensor1.use_count() << std::endl;

    // Un deuxième pointeur partage la propriété
    std::shared_ptr<Sensor> sensor2 = sensor1;

    std::cout << "Apres partage : "
              << sensor1.use_count() << std::endl;

    std::cout << "Valeur du capteur : "
              << sensor2->getValue() << std::endl;

    // Suppression du deuxième propriétaire
    sensor2.reset();

    std::cout << "Apres reset de sensor2 : "
              << sensor1.use_count() << std::endl;


    std::cout << "\n===== DEMONSTRATION WEAK_PTR =====\n";

    // weak_ptr observe le capteur sans partager sa propriété
    std::weak_ptr<Sensor> weakSensor = sensor1;

    std::cout << "Nombre de proprietaires : "
              << sensor1.use_count() << std::endl;

    // Vérifier si l'objet existe encore
    if (auto sharedSensor = weakSensor.lock()) {

        std::cout << "Le capteur existe encore.\n";

        std::cout << "Nom : "
                  << sharedSensor->getName() << std::endl;

    } else {

        std::cout << "Le capteur n'existe plus.\n";
    }

    // Suppression du dernier propriétaire
    sensor1.reset();

    // Vérifier si weak_ptr observe encore un objet
    if (weakSensor.expired()) {

        std::cout << "Le capteur a ete detruit.\n";

    } else {

        std::cout << "Le capteur existe encore.\n";
    }

        std::cout << "\n===== DEMONSTRATION UNIQUE_PTR ET RAII =====\n";

    {
        std::unique_ptr<Sensor> sensor3 =
            std::make_unique<Sensor>(
                3,
                "Pressure Sensor",
                "Factory",
                "Pressure",
                30.5,
                2000,
                true
            );

        std::cout << "Capteur cree avec unique_ptr.\n";
        std::cout << "Nom : " << sensor3->getName() << std::endl;

    } // Destruction automatique de sensor3 ici

    std::cout << "Fin du bloc : le capteur est automatiquement detruit.\n";

    return 0;
}