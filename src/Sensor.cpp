#include "Sensor.h"

// Constructeur
Sensor::Sensor(int id,
               const std::string& name,
               const std::string& location,
               const std::string& type,
               double value,
               std::int64_t timestamp,
               bool active)
    : id(id),
      name(name),
      location(location),
      type(type),
      value(value),
      timestamp(timestamp),
      active(active)
{
}

// Getters
int Sensor::getId() const {
    return id;
}

std::string Sensor::getName() const {
    return name;
}

std::string Sensor::getLocation() const {
    return location;
}

std::string Sensor::getType() const {
    return type;
}

double Sensor::getValue() const {
    return value;
}

std::int64_t Sensor::getTimestamp() const {
    return timestamp;
}

bool Sensor::isActive() const {
    return active;
}

// Setters
void Sensor::setName(const std::string& newName) {
    name = newName;
}

void Sensor::setLocation(const std::string& newLocation) {
    location = newLocation;
}

void Sensor::setType(const std::string& newType) {
    type = newType;
}

void Sensor::setValue(double newValue) {
    value = newValue;
}

void Sensor::setTimestamp(std::int64_t newTimestamp) {
    timestamp = newTimestamp;
}

void Sensor::setActive(bool newActive) {
    active = newActive;
}
