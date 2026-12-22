#ifndef SENSOR_H
#define SENSOR_H

#include <string>
#include <cstdint>

/*
Regles de validation d'un capteur (std::invalid_argument sinon) :
- id        : strictement positif
- name      : non vide (hors espaces)
- location  : non vide (hors espaces)
- type      : non vide (hors espaces)
- value     : nombre fini (ni NaN, ni infini)
- timestamp : positif ou nul
Le constructeur et les setters appliquent les memes regles :
un Sensor ne peut donc jamais etre dans un etat invalide.
*/

class Sensor {
private:
    int id;
    std::string name;
    std::string location;
    std::string type;
    double value;
    std::int64_t timestamp;
    bool active;

public:
    Sensor(int id,
           const std::string& name,
           const std::string& location,
           const std::string& type,
           double value,
           std::int64_t timestamp,
           bool active);

    void setName(const std::string& name);
    void setLocation(const std::string& location);
    void setType(const std::string& type);
    void setValue(double value);
    void setTimestamp(std::int64_t timestamp);
    void setActive(bool active);

    int getId() const;
    std::string getName() const;
    std::string getLocation() const;
    std::string getType() const;
    double getValue() const;
    std::int64_t getTimestamp() const;
    bool isActive() const;
};

#endif