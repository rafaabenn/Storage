// M04 / M05 : situations d'invalidation d'iterateurs et leurs corrections.
// Explications detaillees : docs/iterateurs.md
//
// Les versions incorrectes ne sont PAS executees (comportement indefini) :
// elles sont donnees en commentaire, seule la correction est executee.

#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

// ---------------------------------------------------------------------------
// Situation 1 : erase() dans une boucle sur std::map
// ---------------------------------------------------------------------------
void demoMapErase() {
    std::cout << "===== 1. ERASE PENDANT UN PARCOURS (std::map) =====\n";

    std::map<int, bool> sensors = {
        {1, true}, {2, false}, {3, true}, {4, false}, {5, true}
    };

    // INCORRECT :
    //   for (auto it = sensors.begin(); it != sensors.end(); ++it)
    //       if (!it->second) sensors.erase(it);   // it devient invalide
    //                                               // puis ++it -> UB
    //
    // Cause : erase(it) detruit le noeud pointe par it. L'incrementer ensuite
    // lit de la memoire liberee.

    // CORRECT : erase() renvoie l'iterateur vers l'element suivant
    for (auto it = sensors.begin(); it != sensors.end(); ) {
        if (!it->second)
            it = sensors.erase(it);
        else
            ++it;
    }

    // Alternative C++20 : std::erase_if(sensors, predicat);

    std::cout << "Capteurs actifs restants :";
    for (const auto& [id, active] : sensors)
        std::cout << ' ' << id;
    std::cout << "\n\n";
}

// ---------------------------------------------------------------------------
// Situation 2 : rehash de std::unordered_map
// ---------------------------------------------------------------------------
void demoRehash() {
    std::cout << "===== 2. REHASH (std::unordered_map) =====\n";

    std::unordered_map<int, std::string> sensors;
    sensors.emplace(1, "Temperature");
    sensors.emplace(2, "Pressure");

    auto it = sensors.find(1);
    const std::string* pointer = &it->second;

    std::size_t bucketsBefore = sensors.bucket_count();

    // Des insertions qui depassent max_load_factor() provoquent un rehash
    for (int id = 3; id <= 1000; ++id)
        sensors.emplace(id, "Humidity");

    std::cout << "Buckets : " << bucketsBefore << " -> "
              << sensors.bucket_count() << " (rehash)\n";

    // INCORRECT : ++it ou toute comparaison de parcours avec it apres le rehash
    // Cause : le rehash redistribue les elements dans de nouveaux buckets,
    // les ITERATEURS sont invalides.
    //
    // A savoir : les REFERENCES et POINTEURS vers les elements restent valides
    // (les noeuds ne sont pas deplaces). pointer est donc toujours utilisable.
    std::cout << "Pointeur toujours valide : " << *pointer << '\n';

    // CORRECT : refaire la recherche apres une insertion
    // (ou appeler reserve() avant les insertions pour eviter le rehash)
    it = sensors.find(1);
    std::cout << "Nouvel iterateur : " << it->second << "\n\n";
}

// ---------------------------------------------------------------------------
// Situation 3 : reallocation de std::vector (resultat de getAll())
// ---------------------------------------------------------------------------
void demoVectorReallocation() {
    std::cout << "===== 3. REALLOCATION (std::vector) =====\n";

    std::vector<int> ids = {1, 2, 3};
    ids.shrink_to_fit();

    // INCORRECT :
    //   int& first = ids[0];
    //   ids.push_back(4);          // capacite depassee -> reallocation
    //   std::cout << first;        // reference pendante -> UB
    //
    // Cause : quand size() depasse capacity(), le vector alloue un nouveau
    // bloc, deplace les elements et libere l'ancien. Iterateurs, references
    // et pointeurs deviennent tous invalides.

    std::size_t capacityBefore = ids.capacity();

    // CORRECT : garder un INDEX (stable) plutot qu'une reference,
    // ou appeler reserve() avant les insertions.
    std::size_t firstIndex = 0;
    ids.push_back(4);

    std::cout << "Capacite : " << capacityBefore << " -> " << ids.capacity()
              << " (reallocation)\n";
    std::cout << "Premier element via l'index : " << ids[firstIndex] << '\n';

    std::vector<int> reserved;
    reserved.reserve(100);
    reserved.push_back(1);
    int* stable = &reserved[0];
    for (int i = 2; i <= 100; ++i)
        reserved.push_back(i);
    std::cout << "Avec reserve(100), pointeur toujours valide : " << *stable << "\n";
}

int main() {
    demoMapErase();
    demoRehash();
    demoVectorReallocation();
    return 0;
}
