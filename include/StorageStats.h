#ifndef STORAGESTATS_H
#define STORAGESTATS_H

#include <cstddef>

struct StorageStats {
    std::size_t totalSensors = 0;
    std::size_t activeSensors = 0;
    std::size_t inactiveSensors = 0;
    double averageValue = 0.0; //moyenne des valeurs mesurees
};

#endif