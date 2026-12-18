//Son rôle est de créer la stratégie demandée.
//StorageFactory::create(StorageType::MAP);
//StorageFactory::create(StorageType::HASH);
//Cela permet de centraliser la création des objets.

#ifndef STORAGEFACTORY_H
#define STORAGEFACTORY_H

#include "IStorage.h"
#include "StorageTypes.h"
#include <memory>

class StorageFactory {
public:
    static std::unique_ptr<IStorage> create(StorageType type);
};

#endif