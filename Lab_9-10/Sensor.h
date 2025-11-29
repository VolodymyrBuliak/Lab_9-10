#pragma once
#include <string>
#include <iostream>

class Sensor {
protected:
    std::string name; 
    bool isActive;    

public:
    Sensor(std::string n, bool active);
    virtual ~Sensor() {} 

    virtual void printInfo() const;

    std::string getName() const;
    bool getStatus() const;
};