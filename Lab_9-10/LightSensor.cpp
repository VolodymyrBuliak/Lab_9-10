#include "LightSensor.h"

LightSensor::LightSensor(std::string n, bool active, double lux) 
    : Sensor(n, active) {
    setIllumination(lux);
}

void LightSensor::setIllumination(double lux) {
    if (lux < 0) {
        std::cout << "Помилка! Освітленість не може бути від'ємною. Встановлено 0.\n";
        illumination = 0.0;
    } else {
        illumination = lux;
    }
}

double LightSensor::getIllumination() const { return illumination; }

void LightSensor::printInfo() const {
    std::cout << "--- Датчик Світла ---\n";
    std::cout << "Назва: " << name << "\n";
    std::cout << "Статус: " << (isActive ? "Активний" : "Вимкнений") << "\n";
    std::cout << "Освітленість: " << illumination << " Lux\n";
}