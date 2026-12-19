//responsable de tests de performance
/*
Elle comparera les deux stratégies sur différentes tailles :
- 1 000 capteurs.
- 10 000 capteurs.
- 100 000 capteurs.
*/
//les operations seront mesurees avec 
//std::chrono::steady_clock
//Chaque expérience sera répétée au moins cinq fois

#ifndef BENCHMARK_H
#define BENCHMARK_H

class Benchmark {
public:
    static void run();
};

#endif