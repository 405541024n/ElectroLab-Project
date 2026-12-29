#include "Circuit.h"

#include <stdexcept>

#include <cmath>


Circuit::Circuit(char connection, double voltage)
    : connection(connection), voltage(voltage) {

    if (connection != 'S' && connection != 's' &&
        connection != 'P' && connection != 'p') {
        throw std::invalid_argument("Invalid connection type.");
    }

    if (!std::isfinite(voltage) ||
        voltage < 0 ||
        voltage > 1000000) {
        throw std::invalid_argument("Invalid voltage.");
    }
}

void Circuit::addResistor(const Resistor& resistor) {
    if (resistors.size() >= 1000) {
        throw std::invalid_argument("Too many resistors.");
    }

    for (const auto& existing : resistors) {
        if (existing.getName() == resistor.getName()) {
            throw std::invalid_argument("Duplicate resistor name.");
        }
    }

    resistors.push_back(resistor);
}

char Circuit::getConnection() const {
    return connection;
}

double Circuit::getVoltage() const {
    return voltage;
}

const std::vector<Resistor>& Circuit::getResistors() const {
    return resistors;
}

bool Circuit::isValid() const {
    return !resistors.empty() && resistors.size() <= 1000;
}