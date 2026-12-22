#include "Benchmark.h"
#include "StorageFactory.h"
#include "InstrumentedStorage.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;
using namespace std::chrono;

constexpr int REPETITIONS = 5;
constexpr int RANGE_QUERIES = 100;
const string RESULTS_FILE = "results/benchmarks.txt";

// Buffer qui duplique tout ce qui est ecrit vers deux destinations
// (console + fichier)
class TeeBuffer : public streambuf
{
public:
    TeeBuffer(streambuf* first, streambuf* second)
        : first(first), second(second) {}

protected:
    int overflow(int c) override
    {
        if (c == EOF)
            return traits_type::not_eof(c);

        const int r1 = first->sputc(static_cast<char>(c));
        const int r2 = second->sputc(static_cast<char>(c));

        return (r1 == EOF || r2 == EOF) ? EOF : c;
    }

    int sync() override
    {
        const int r1 = first->pubsync();
        const int r2 = second->pubsync();
        return (r1 == 0 && r2 == 0) ? 0 : -1;
    }

private:
    streambuf* first;
    streambuf* second;
};

// Redirige cout vers console + fichier, et restaure cout a la destruction
// (meme si une exception est levee pendant le benchmark)
class CoutTee
{
public:
    explicit CoutTee(ofstream& file)
        : tee(cout.rdbuf(), file.rdbuf()),
          original(cout.rdbuf(&tee)) {}

    ~CoutTee()
    {
        cout.flush();
        cout.rdbuf(original);
    }

    CoutTee(const CoutTee&) = delete;
    CoutTee& operator=(const CoutTee&) = delete;

private:
    TeeBuffer tee;
    streambuf* original;
};

// Génération des capteurs pour les tests
vector<Sensor> generateSensors(int n)
{
    vector<Sensor> data;
    data.reserve(static_cast<size_t>(n));

    for (int i = 1; i <= n; ++i)
    {
        data.emplace_back(
            i,
            "Sensor_" + to_string(i),
            "Location_" + to_string(i % 10),
            "Temperature",
            20.0 + (i % 100),
            static_cast<int64_t>(i),
            true
        );
    }

    return data;
}

// Calcule la moyenne de 5 exécutions
// Chaque opération retourne son temps en millisecondes
template <typename Function>
double measureAverage(Function operation)
{
    double total = 0.0;

    for (int rep = 0; rep < REPETITIONS; ++rep)
    {
        total += operation();
    }

    return total / REPETITIONS;
}

// Remplit le stockage avec les capteurs
void fillStorage(IStorage& storage, const vector<Sensor>& data)
{
    for (const auto& sensor : data)
    {
        storage.add(sensor);
    }
}

// Exécution des benchmarks pour une stratégie
void benchmarkStorage(StorageType type, const string& name, int n)
{
    const auto data = generateSensors(n);

    // 1. BENCHMARK INSERTION
    double insertionTime = measureAverage([&]()
    {
        auto storage = StorageFactory::create(type);

        auto start = steady_clock::now();

        fillStorage(*storage, data);

        auto end = steady_clock::now();

        if (storage->getAll().size() != data.size())
        {
            throw runtime_error("Erreur pendant le benchmark insertion");
        }

        return duration<double, milli>(end - start).count();
    });

    // 2. BENCHMARK RECHERCHE
    double searchTime = measureAverage([&]()
    {
        auto storage = StorageFactory::create(type);
        fillStorage(*storage, data);

        auto start = steady_clock::now();

        size_t found = 0;

        for (int id = 1; id <= n; ++id)
        {
            if (storage->find(id).has_value())
            {
                ++found;
            }
        }

        auto end = steady_clock::now();

        if (found != static_cast<size_t>(n))
        {
            throw runtime_error("Erreur pendant le benchmark recherche");
        }

        return duration<double, milli>(end - start).count();
    });

    // 3. BENCHMARK SUPPRESSION
    double deletionTime = measureAverage([&]()
    {
        auto storage = StorageFactory::create(type);
        fillStorage(*storage, data);

        auto start = steady_clock::now();

        size_t removed = 0;

        for (int id = 1; id <= n; ++id)
        {
            if (storage->remove(id))
            {
                ++removed;
            }
        }

        auto end = steady_clock::now();

        if (removed != static_cast<size_t>(n))
        {
            throw runtime_error("Erreur pendant le benchmark suppression");
        }

        return duration<double, milli>(end - start).count();
    });

    // 4. BENCHMARK PARCOURS COMPLET
    double traversalTime = measureAverage([&]()
    {
        auto storage = StorageFactory::create(type);
        fillStorage(*storage, data);

        auto start = steady_clock::now();

        auto result = storage->getAll();

        auto end = steady_clock::now();

        if (result.size() != data.size())
        {
            throw runtime_error("Erreur pendant le benchmark parcours");
        }

        return duration<double, milli>(end - start).count();
    });

    // 5. BENCHMARK RECHERCHE PAR INTERVALLE
    double rangeTime = measureAverage([&]()
    {
        auto storage = StorageFactory::create(type);
        fillStorage(*storage, data);

        auto start = steady_clock::now();

        size_t totalFound = 0;
        const int intervalSize = max(1, n / RANGE_QUERIES);

        for (int q = 0; q < RANGE_QUERIES; ++q)
        {
            int minId = 1 + (q * n / RANGE_QUERIES);
            int maxId = min(minId + intervalSize - 1, n);

            auto result = storage->getRange(minId, maxId);

            totalFound += result.size();
        }

        auto end = steady_clock::now();

        if (totalFound == 0)
        {
            throw runtime_error("Erreur pendant le benchmark intervalle");
        }

        return duration<double, milli>(end - start).count();
    });

    // Affichage des résultats
    cout << "\n========================================\n";
    cout << "Stockage : " << name << endl;
    cout << "Nombre de capteurs : " << n << endl;
    cout << "========================================\n";

    cout << fixed << setprecision(4);

    cout << "Insertion       : " << insertionTime << " ms\n";
    cout << "Recherche       : " << searchTime << " ms\n";
    cout << "Suppression     : " << deletionTime << " ms\n";
    cout << "Parcours        : " << traversalTime << " ms\n";
    cout << "Recherche range : " << rangeTime << " ms\n";
}

// Crée un stockage avec ou sans instrumentation
unique_ptr<IStorage> createTestStorage(
    StorageType type,
    bool instrumentation)
{
    auto storage = StorageFactory::create(type);

    if (instrumentation)
    {
        return make_unique<InstrumentedStorage>(
            move(storage)
        );
    }

    return storage;
}

// Mesure le temps moyen d'une opération
template <typename Function>
double measureDecoratorTest(Function operation)
{
    double total = 0.0;

    for (int i = 0; i < REPETITIONS; ++i)
    {
        total += operation();
    }

    return total / REPETITIONS;
}

// Compare les performances avec et sans Decorator
void benchmarkDecorator(StorageType type,
                        const string& name,
                        int n)
{
    auto data = generateSensors(n);

    cout << "\n========================================\n";
    cout << "DECORATOR : " << name << endl;
    cout << "Nombre de capteurs : " << n << endl;
    cout << "========================================\n";

    // 1. INSERTION
    auto testInsertion = [&](bool instrumented)
    {
        return measureDecoratorTest([&]()
        {
            auto storage = createTestStorage(type, instrumented);

            auto start = steady_clock::now();

            fillStorage(*storage, data);

            auto end = steady_clock::now();

            return duration<double, milli>(end - start).count();
        });
    };

    // 2. RECHERCHE
    auto testSearch = [&](bool instrumented)
    {
        return measureDecoratorTest([&]()
        {
            auto storage = createTestStorage(type, instrumented);
            fillStorage(*storage, data);

            auto start = steady_clock::now();

            size_t found = 0;

            for (int id = 1; id <= n; ++id)
            {
                if (storage->find(id).has_value())
                    ++found;
            }

            auto end = steady_clock::now();

            if (found != static_cast<size_t>(n))
                throw runtime_error("Erreur recherche Decorator");

            return duration<double, milli>(end - start).count();
        });
    };

    // 3. MODIFICATION
    auto testUpdate = [&](bool instrumented)
    {
        return measureDecoratorTest([&]()
        {
            auto storage = createTestStorage(type, instrumented);
            fillStorage(*storage, data);

            auto start = steady_clock::now();

            size_t updated = 0;

            for (const auto& sensor : data)
            {
                Sensor newSensor(
                    sensor.getId(),
                    sensor.getName(),
                    sensor.getLocation(),
                    sensor.getType(),
                    sensor.getValue() + 1.0,
                    sensor.getTimestamp(),
                    sensor.isActive()
                );

                if (storage->update(sensor.getId(), newSensor))
                    ++updated;
            }

            auto end = steady_clock::now();

            if (updated != static_cast<size_t>(n))
                throw runtime_error("Erreur modification Decorator");

            return duration<double, milli>(end - start).count();
        });
    };

    // 4. SUPPRESSION
    auto testDeletion = [&](bool instrumented)
    {
        return measureDecoratorTest([&]()
        {
            auto storage = createTestStorage(type, instrumented);
            fillStorage(*storage, data);

            auto start = steady_clock::now();

            size_t removed = 0;

            for (int id = 1; id <= n; ++id)
            {
                if (storage->remove(id))
                    ++removed;
            }

            auto end = steady_clock::now();

            if (removed != static_cast<size_t>(n))
                throw runtime_error("Erreur suppression Decorator");

            return duration<double, milli>(end - start).count();
        });
    };

    // Calcul et affichage des résultats
    auto displayResult = [](const string& operation,
                            double without,
                            double with)
    {
        double overhead = 0.0;

        if (without > 0.0)
        {
            overhead = ((with - without) / without) * 100.0;
        }

        cout << "\n" << operation << endl;
        cout << "Sans Decorator : " << without << " ms\n";
        cout << "Avec Decorator : " << with << " ms\n";
        cout << "Surcout        : " << overhead << " %\n";
    };

    displayResult("INSERTION",
                  testInsertion(false),
                  testInsertion(true));

    displayResult("RECHERCHE",
                  testSearch(false),
                  testSearch(true));

    displayResult("MODIFICATION",
                  testUpdate(false),
                  testUpdate(true));

    displayResult("SUPPRESSION",
                  testDeletion(false),
                  testDeletion(true));
}


// Fonction principale du benchmark
void Benchmark::run()
{
    vector<int> sizes = {1000, 10000, 100000};

    filesystem::create_directories(
        filesystem::path(RESULTS_FILE).parent_path());

    // ios::app : chaque execution est ajoutee a la fin du fichier
    ofstream file(RESULTS_FILE, ios::app);
    if (!file)
    {
        throw runtime_error("Impossible d'ouvrir " + RESULTS_FILE);
    }

    // Tout ce qui est affiche avec cout pendant le benchmark
    // est aussi ecrit dans le fichier
    CoutTee tee(file);
    const ios::fmtflags savedFlags = cout.flags();
    const streamsize savedPrecision = cout.precision();

    cout << "\n";
    cout << "########################################\n";
    cout << "       BENCHMARK DU MOTEUR DE STOCKAGE\n";
    cout << "########################################\n";

    // Date et heure de l'execution
    const time_t now = time(nullptr);
    cout << "Date d'execution      : "
         << put_time(localtime(&now), "%d/%m/%Y %H:%M:%S") << '\n';

    cout << "Nombre de repetitions : " << REPETITIONS << endl;

    for (int n : sizes)
    {
        cout << "\n\n********** TEST AVEC " << n
             << " CAPTEURS **********\n";

        benchmarkStorage(StorageType::MAP, "MapStorage", n);

        benchmarkStorage(StorageType::HASH, "HashStorage", n);
    }

    cout << "\n\nBenchmark termine avec succes !\n";

        cout << "\n\n########################################\n";
    cout << "       BENCHMARK DU DECORATOR\n";
    cout << "########################################\n";

    for (int n : sizes)
    {
        cout << "\n\n********** TEST AVEC "
             << n << " CAPTEURS **********\n";

        benchmarkDecorator(StorageType::MAP, "MapStorage", n);

        benchmarkDecorator(StorageType::HASH, "HashStorage", n);
    }

    cout << "\nResultats enregistres dans " << RESULTS_FILE << "\n";

    cout.flags(savedFlags);
    cout.precision(savedPrecision);
}