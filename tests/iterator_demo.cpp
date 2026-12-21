#include <iostream>
#include <map>
#include <unordered_map>

int main() {

    std::cout << "===== DEMONSTRATION MAP =====\n";

    std::map<int, std::string> mapSensors;

    mapSensors.emplace(1, "Temperature");
    mapSensors.emplace(2, "Pressure");

    auto mapIterator = mapSensors.find(1);

    std::cout << "Avant insertion : "
              << mapIterator->second << std::endl;

    // Insertion d'un nouvel element
    mapSensors.emplace(3, "Humidity");

    // L'iterateur reste valide avec map
    std::cout << "Apres insertion : "
              << mapIterator->second << std::endl;


    std::cout << "\n===== DEMONSTRATION UNORDERED_MAP =====\n";

    std::unordered_map<int, std::string> hashSensors;

    hashSensors.emplace(1, "Temperature");
    hashSensors.emplace(2, "Pressure");

    // Forcer un rehash pour la demonstration
    hashSensors.max_load_factor(0.1f);
    hashSensors.rehash(2);

    auto hashIterator = hashSensors.find(1);

    std::cout << "Avant rehash : "
              << hashIterator->second << std::endl;

    // Forcer une nouvelle organisation interne
    hashSensors.rehash(hashSensors.bucket_count() * 2);

    std::cout << "Rehash effectue.\n";

    // Ne PAS reutiliser hashIterator ici :
    // Il est invalide apres le rehash.

    // On recherche un nouvel iterateur
    auto newHashIterator = hashSensors.find(1);

    if (newHashIterator != hashSensors.end()) {
        std::cout << "Apres rehash : "
                  << newHashIterator->second << std::endl;
    }

    return 0;
}