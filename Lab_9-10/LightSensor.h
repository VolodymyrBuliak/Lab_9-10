#pragma once
#include "Sensor.h"

class LightSensor : public Sensor {
private:
    double illumination; 

public:
    LightSensor(std::string n, bool active, double lux);

    void printInfo() const override;


    void setIllumination(double lux);
    double getIllumination() const;
};