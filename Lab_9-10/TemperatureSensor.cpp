#include "TemperatureSensor.h"

TemperatureSensor::TemperatureSensor(std::string n, bool active, double temp) 
    : Sensor(n, active) {
    setTemperature(temp); 
}

void TemperatureSensor::setTemperature(double temp) {
    if (temp < -273.15) {
        std::cout << "Помилка! Температура не може бути нижче -273.15 C. Встановлено 0.\n";
        temperature = 0.0;
    } else {
        temperature = temp;
    }
}

double TemperatureSensor::getTemperature() const { return temperature; }

void TemperatureSensor::printInfo() const {
    std::cout << "--- Датчик Температури ---\n";
    std::cout << "Назва: " << name << "\n";
    std::cout << "Статус: " << (isActive ? "Активний" : "Вимкнений") << "\n";
    std::cout << "Поточна температура: " << temperature << " C\n";
}