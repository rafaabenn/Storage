
#include "StorageManager.h"
#include "Benchmark.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cstdint>

using namespace std;

// ====================== SAISIE SECURISEE ======================

int readInt(const string& message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Entree invalide. Reessayez.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& message) {
    double value;

    while (true) {
        cout << message;

        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Entree invalide. Reessayez.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readString(const string& message) {
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

bool readStatus() {
    int choice;

    do {
        cout << "Statut (1 = Actif, 0 = Inactif) : ";
        choice = readInt("");

        if (choice != 0 && choice != 1)
            cout << "Choix invalide.\n";

    } while (choice != 0 && choice != 1);

    return choice == 1;
}

// ====================== CREATION CAPTEUR ======================

Sensor inputSensor() {
    cout << "\n--- Informations du capteur ---\n";

    int id = readInt("ID : ");
    string name = readString("Nom : ");
    string location = readString("Localisation : ");
    string type = readString("Type : ");
    double value = readDouble("Valeur mesuree : ");
    int64_t timestamp = readInt("Timestamp : ");
    bool active = readStatus();

    return Sensor(
        id, name, location, type,
        value, timestamp, active
    );
}

// ====================== AFFICHAGE ======================

void displaySensor(const Sensor& sensor) {
    cout << "\n--------------------------------\n";
    cout << "ID           : " << sensor.getId() << '\n';
    cout << "Nom          : " << sensor.getName() << '\n';
    cout << "Localisation : " << sensor.getLocation() << '\n';
    cout << "Type         : " << sensor.getType() << '\n';
    cout << "Valeur       : " << sensor.getValue() << '\n';
    cout << "Timestamp    : " << sensor.getTimestamp() << '\n';
    cout << "Statut       : "
         << (sensor.isActive() ? "Actif" : "Inactif") << '\n';
    cout << "--------------------------------\n";
}

void displaySensors(const vector<Sensor>& sensors) {
    if (sensors.empty()) {
        cout << "\nAucun capteur trouve.\n";
        return;
    }

    for (const auto& sensor : sensors)
        displaySensor(sensor);

    cout << "\nNombre de capteurs : " << sensors.size() << '\n';
}

// ====================== MENU FILTRAGE ======================

void filterMenu(StorageManager& manager) {
    cout << "\n===== FILTRAGE =====\n";
    cout << "1. Filtrer par type\n";
    cout << "2. Filtrer par statut\n";
    cout << "3. Filtrer par localisation\n";

    int choice = readInt("Votre choix : ");

    switch (choice) {
        case 1: {
            string type = readString("Type recherche : ");
            displaySensors(manager.filterByType(type));
            break;
        }

        case 2: {
            bool active = readStatus();
            displaySensors(manager.filterByStatus(active));
            break;
        }

        case 3: {
            string location = readString("Localisation recherchee : ");
            displaySensors(manager.filterByLocation(location));
            break;
        }

        default:
            cout << "Choix invalide.\n";
    }
}

// ====================== STATISTIQUES ======================

void displayStatistics(StorageManager& manager) {
    StorageStats stats = manager.getStatistics();

    cout << "\n===== STATISTIQUES =====\n";
    cout << "Total des capteurs : " << stats.totalSensors << '\n';
    cout << "Capteurs actifs    : " << stats.activeSensors << '\n';
    cout << "Capteurs inactifs  : " << stats.inactiveSensors << '\n';
    cout << fixed << setprecision(2);
    cout << "Valeur moyenne     : " << stats.averageValue << '\n';
}

// ====================== MENU PRINCIPAL ======================

void displayMenu() {
    cout << "\n";
    cout << "========================================\n";
    cout << "       SENSOR STORAGE ENGINE\n";
    cout << "========================================\n";
    cout << "1.  Ajouter un capteur\n";
    cout << "2.  Rechercher un capteur\n";
    cout << "3.  Modifier un capteur\n";
    cout << "4.  Supprimer un capteur\n";
    cout << "5.  Afficher tous les capteurs\n";
    cout << "6.  Parcours par ID croissant\n";
    cout << "7.  Recherche par intervalle\n";
    cout << "8.  Filtrer les capteurs\n";
    cout << "9.  Afficher les statistiques\n";
    cout << "10. Reinitialiser le stockage\n";
    cout << "11. Changer de strategie\n";
    cout << "12. Lancer les benchmarks\n";
    cout << "13. Activer l'instrumentation\n";
    cout << "14. Afficher les statistiques du Decorator\n";
    cout << "0.  Quitter\n";
    cout << "========================================\n";
}

// ====================== MAIN ======================

int main() {
    StorageType currentType = StorageType::MAP;
    StorageManager manager(currentType);

    int choice;

    do {
        displayMenu();
        choice = readInt("Votre choix : ");

        try {
            switch (choice) {

                case 1: {
                    Sensor sensor = inputSensor();
                    manager.addSensor(sensor);
                    cout << "\nCapteur ajoute avec succes.\n";
                    break;
                }

                case 2: {
                    int id = readInt("ID du capteur : ");
                    auto sensor = manager.findSensor(id);

                    if (sensor.has_value())
                        displaySensor(*sensor);
                    else
                        cout << "\nCapteur introuvable.\n";

                    break;
                }

                case 3: {
                    int id = readInt("ID du capteur a modifier : ");

                    if (!manager.findSensor(id).has_value()) {
                        cout << "\nCapteur introuvable.\n";
                        break;
                    }

                    cout << "Saisissez les nouvelles informations :\n";
                    Sensor sensor = inputSensor();

                    if (sensor.getId() != id) {
                        cout << "Erreur : l'ID doit rester identique.\n";
                        break;
                    }

                    if (manager.updateSensor(id, sensor))
                        cout << "Capteur modifie avec succes.\n";
                    else
                        cout << "Modification impossible.\n";

                    break;
                }

                case 4: {
                    int id = readInt("ID du capteur a supprimer : ");

                    if (manager.removeSensor(id))
                        cout << "Capteur supprime avec succes.\n";
                    else
                        cout << "Capteur introuvable.\n";

                    break;
                }

                case 5: {
                    displaySensors(manager.getAllSensors());
                    break;
                }

                case 6: {
                    // getAllSensors retourne les capteurs tries
                    // par ID croissant dans les deux strategies.
                    displaySensors(manager.getAllSensors());
                    break;
                }

                case 7: {
                    int minId = readInt("ID minimum : ");
                    int maxId = readInt("ID maximum : ");

                    if (minId > maxId) {
                        cout << "Intervalle invalide.\n";
                        break;
                    }

                    displaySensors(
                        manager.getSensorsInRange(minId, maxId)
                    );

                    break;
                }

                case 8: {
                    filterMenu(manager);
                    break;
                }

                case 9: {
                    displayStatistics(manager);
                    break;
                }

                case 10: {
                    int confirmation = readInt(
                        "Confirmer la reinitialisation ? (1 = Oui, 0 = Non) : "
                    );

                    if (confirmation == 1) {
                        manager.clear();
                        cout << "Stockage reinitialise.\n";
                    } else {
                        cout << "Operation annulee.\n";
                    }

                    break;
                }

                case 11: {
                    cout << "\n1. MapStorage\n";
                    cout << "2. HashStorage\n";

                    int strategy = readInt("Nouvelle strategie : ");

                    if (strategy == 1) {
                        manager.changeStrategy(StorageType::MAP);
                        currentType = StorageType::MAP;
                        cout << "Strategie MAP activee.\n";
                    }
                    else if (strategy == 2) {
                        manager.changeStrategy(StorageType::HASH);
                        currentType = StorageType::HASH;
                        cout << "Strategie HASH activee.\n";
                    }
                    else {
                        cout << "Choix invalide.\n";
                    }

                    break;
                }

                case 12: {
                    Benchmark::run();
                    break;
                }

                case 13: {
                    manager.enableInstrumentation();
                    cout << "Instrumentation activee.\n";
                    break;
                }

                case 14: {
                    manager.displayInstrumentationStatistics();
                    break;
                }

                case 0:
                    cout << "\nFermeture de l'application.\n";
                    break;

                default:
                    cout << "\nChoix invalide.\n";
            }
        }
        catch (const exception& e) {
            cout << "\nErreur : " << e.what() << '\n';
        }

    } while (choice != 0);

    return 0;
}
