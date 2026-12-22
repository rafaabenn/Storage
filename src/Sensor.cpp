#include "Sensor.h"

#include <cmath>
#include <stdexcept>

// ====================== VALIDATION ======================

namespace {

int validateId(int id) {
    if (id <= 0) {
        throw std::invalid_argument("ID invalide : doit etre strictement positif.");
    }
    return id;
}

const std::string& validateText(const std::string& text, const std::string& field) {
    if (text.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument(field + " invalide : ne doit pas etre vide.");
    }
    return text;
}

double validateValue(double value) {
    if (!std::isfinite(value)) {
        throw std::invalid_argument("Valeur invalide : doit etre un nombre fini.");
    }
    return value;
}

std::int64_t validateTimestamp(std::int64_t timestamp) {
    if (timestamp < 0) {
        throw std::invalid_argument("Timestamp invalide : doit etre positif ou nul.");
    }
    return timestamp;
}

} // namespace

// Constructeur : chaque champ est valide avant la construction
Sensor::Sensor(int id,
               const std::string& name,
               const std::string& location,
               const std::string& type,
               double value,
               std::int64_t timestamp,
               bool active)
    : id(validateId(id)),
      name(validateText(name, "Nom")),
      location(validateText(location, "Localisation")),
      type(validateText(type, "Type")),
      value(validateValue(value)),
      timestamp(validateTimestamp(timestamp)),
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

// Setters : la validation a lieu avant l'affectation,
// donc en cas d'exception le capteur reste inchange
void Sensor::setName(const std::string& newName) {
    name = validateText(newName, "Nom");
}

void Sensor::setLocation(const std::string& newLocation) {
    location = validateText(newLocation, "Localisation");
}

void Sensor::setType(const std::string& newType) {
    type = validateText(newType, "Type");
}

void Sensor::setValue(double newValue) {
    value = validateValue(newValue);
}

void Sensor::setTimestamp(std::int64_t newTimestamp) {
    timestamp = validateTimestamp(newTimestamp);
}

void Sensor::setActive(bool newActive) {
    active = newActive;
}
