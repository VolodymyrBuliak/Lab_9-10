#include <iostream>
#include <vector>
#include <string>
#include <limits>   
#include <windows.h>
#include "Sensor.h"
#include "TemperatureSensor.h"
#include "LightSensor.h"


void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}


template <typename T>
T getValidNumber(const std::string& prompt) {
    T value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;

        if (std::cin.fail()) {
            std::cin.clear(); 
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); 
            std::cout << ">>> Помилка! Введіть коректне число.\n";
        } else {
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); 
            return value;
        }
    }
}

Sensor* createNewSensor() {
    int type = getValidNumber<int>("Виберіть тип (1 - Температура, 2 - Світло): ");
    
    std::string name;
    std::cout << "Введіть назву сенсора: ";
    std::getline(std::cin, name);

    int statusInt = getValidNumber<int>("Статус (1 - увімк, 0 - вимк): ");
    bool isActive = (statusInt != 0);

    if (type == 1) {
        double temp = getValidNumber<double>("Введіть температуру (C): ");
        return new TemperatureSensor(name, isActive, temp);
    } else if (type == 2) {
        double lux = getValidNumber<double>("Введіть освітленість (Lux): ");
        return new LightSensor(name, isActive, lux);
    } else {
        std::cout << "Невідомий тип! Створено заглушку (базовий сенсор).\n";
        return new Sensor(name, isActive);
    }
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    std::vector<Sensor*> sensors;
    
    while (true) {
        std::cout << "\n=== МЕНЮ КЕРУВАННЯ (Варіант 2) ===\n";
        std::cout << "1. Додати сенсор (в кінець списку)\n";
        std::cout << "2. Вставити сенсор (на конкретну позицію)\n";
        std::cout << "3. Видалити сенсор (за номером)\n";
        std::cout << "4. Показати список усіх сенсорів\n";
        std::cout << "0. Вихід\n";
        
        int choice = getValidNumber<int>("Ваш вибір: ");

        if (choice == 0) break;

        switch (choice) {
        case 1: { 
            Sensor* s = createNewSensor();
            sensors.push_back(s);
            std::cout << "--> Сенсор успішно додано в кінець списку.\n";
            break;
        }
        case 2: { 
            if (sensors.empty()) {
                std::cout << "Список порожній. Додаю першим елементом.\n";
                sensors.push_back(createNewSensor());
            } else {
                std::cout << "Введіть позицію від 1 до " << sensors.size() + 1 << ": ";
                int pos = getValidNumber<int>("") - 1; 

                if (pos < 0 || pos > sensors.size()) {
                    std::cout << ">>> Помилка: Невірний номер позиції!\n";
                } else {
                    Sensor* s = createNewSensor();

                    sensors.insert(sensors.begin() + pos, s); 
                    std::cout << "--> Сенсор вставлено на позицію " << pos + 1 << ".\n";
                }
            }
            break;
        }
        case 3: { 
            if (sensors.empty()) {
                std::cout << ">>> Список порожній, нічого видаляти.\n";
            } else {
                std::cout << "Введіть номер сенсора для видалення (1 - " << sensors.size() << "): ";
                int pos = getValidNumber<int>("") - 1;

                if (pos < 0 || pos >= sensors.size()) {
                    std::cout << ">>> Помилка: Такого номера не існує!\n";
                } else {
                    delete sensors[pos]; 
                    sensors.erase(sensors.begin() + pos);
                    std::cout << "--> Сенсор №" << pos + 1 << " видалено.\n";
                }
            }
            break;
        }
        case 4: { 
            clearScreen();
            std::cout << "\n--- АКТУАЛЬНИЙ СПИСОК ---\n";
            if (sensors.empty()) {
                std::cout << "(Список порожній)\n";
            } else {
                for (size_t i = 0; i < sensors.size(); ++i) {
                    std::cout << "[№" << i + 1 << "] ";
                    sensors[i]->printInfo();
                    std::cout << "-------------------------\n";
                }
            }
            std::cout << "\nНатисніть Enter, щоб продовжити...";
            std::cin.get(); 
            break;
        }
        default:
            std::cout << ">>> Невірний пункт меню.\n";
        }
    }

    for (auto& sensor : sensors) {
        delete sensor;
    }
    sensors.clear();

    return 0;
}