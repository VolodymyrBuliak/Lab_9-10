#pragma once
#include "Sensor.h"

class TemperatureSensor : public Sensor {
private:
    double temperature; 

public:
    TemperatureSensor(std::string n, bool active, double temp);

    void printInfo() const override;
    void setTemperature(double temp);
    double getTemperature() const;
};