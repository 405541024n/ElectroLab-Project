#ifndef CIRCUIT_H

#define CIRCUIT_H


#include "Resistor.h"

#include <vector>


class Circuit {
private:
    char connection;
    double voltage;
    std::vector<Resistor> resistors;

public:
    Circuit(char connection, double voltage);

    void addResistor(const Resistor& resistor);

    char getConnection() const;
    double getVoltage() const;

    const std::vector<Resistor>& getResistors() const;

    bool isValid() const;
};


#endif