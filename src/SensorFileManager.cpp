
#include "SensorFileManager.h"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <cstdint>

using namespace std;

void SensorFileManager::save(
    const StorageManager& manager,
    const string& filename)
{
    const string tempFile = filename + ".tmp";

    ofstream file(tempFile);

    if (!file.is_open()) {
        throw runtime_error("Impossible de creer le fichier temporaire.");
    }

    file << "ID;Name;Location;Type;Value;Timestamp;Active\n";

    for (const auto& sensor : manager.getAllSensors()) {
        file << sensor.getId() << ';'
             << quoted(sensor.getName()) << ';'
             << quoted(sensor.getLocation()) << ';'
             << quoted(sensor.getType()) << ';'
             << sensor.getValue() << ';'
             << sensor.getTimestamp() << ';'
             << (sensor.isActive() ? 1 : 0) << '\n';
    }

    file.close();

    if (!file) {
        throw runtime_error("Erreur pendant l'ecriture du fichier.");
    }

    // Remplacer l'ancien fichier par le nouveau.
    ifstream check(tempFile);
    if (!check.is_open()) {
        throw runtime_error("Fichier temporaire introuvable.");
    }
    check.close();

    if (remove(filename.c_str()) != 0) {
        // Le fichier peut ne pas encore exister.
        ifstream existing(filename);
        if (existing.good()) {
            throw runtime_error("Impossible de remplacer le fichier.");
        }
    }

    if (rename(tempFile.c_str(), filename.c_str()) != 0) {
        throw runtime_error("Impossible de finaliser la sauvegarde.");
    }
}

void SensorFileManager::load(
    StorageManager& manager,
    const string& filename)
{
    ifstream file(filename);

    // Première exécution : le fichier n'existe pas encore.
    if (!file.is_open()) {
        return;
    }

    string line;
    getline(file, line); // Ignorer l'en-tête

    int lineNumber = 1;

    while (getline(file, line)) {
        ++lineNumber;

        if (line.empty()) {
            continue;
        }

        istringstream row(line);

        int id;
        string name, location, type;
        double value;
        int64_t timestamp;
        int active;
        char separator;

        if (!(row >> id >> separator) || separator != ';' ||
            !(row >> quoted(name) >> separator) || separator != ';' ||
            !(row >> quoted(location) >> separator) || separator != ';' ||
            !(row >> quoted(type) >> separator) || separator != ';' ||
            !(row >> value >> separator) || separator != ';' ||
            !(row >> timestamp >> separator) || separator != ';' ||
            !(row >> active) || (active != 0 && active != 1)) {
            throw runtime_error(
                "Donnees invalides a la ligne " + to_string(lineNumber)
            );
        }

        try {
            Sensor sensor(
                id, name, location, type,
                value, timestamp, active == 1
            );

            manager.addSensor(sensor);
        }
        catch (const exception& e) {
            throw runtime_error(
                "Ligne " + to_string(lineNumber) + " : " + e.what()
            );
        }
    }
}
