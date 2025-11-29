#include "Sensor.h"

Sensor::Sensor(std::string n, bool active) : name(n), isActive(active) {}

void Sensor::printInfo() const {
    std::cout << "--- Базовий Сенсор ---\n";
    std::cout << "Назва: " << name << "\n";
    std::cout << "Статус: " << (isActive ? "Активний" : "Вимкнений") << "\n";
}

std::string Sensor::getName() const { return name; }
bool Sensor::getStatus() const { return isActive; }