#include "Resistor.h"

#include <cmath>


Resistor::Resistor(const std::string& name, double resistance)
    : name(name), resistance(resistance) {

    if (name.empty() ||
        name.find_first_of(" \t\r\n") != std::string::npos) {
        throw std::invalid_argument("Invalid resistor name.");
    }

    if (!std::isfinite(resistance) ||
        resistance < 0.000001 ||
        resistance > 1000000000000.0) {
        throw std::invalid_argument("Invalid resistance value.");
    }
}

std::string Resistor::getName() const {
    return name;
}

double Resistor::getResistance() const {
    return resistance;
}