
#ifndef SENSORFILEMANAGER_H
#define SENSORFILEMANAGER_H

#include "StorageManager.h"
#include <string>

class SensorFileManager {
public:
    static void load(StorageManager& manager,
                     const std::string& filename);

    static void save(const StorageManager& manager,
                     const std::string& filename);
};

#endif
