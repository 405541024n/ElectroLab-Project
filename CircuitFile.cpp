#include "CircuitFile.h"

#include <fstream>

#include <set>

#include <cmath>


bool CircuitFile::save(const Circuit& circuit,
                       const std::string& filename) {
    if (!circuit.isValid()) {
        return false;
    }

    std::ofstream file(filename.c_str());

    if (!file) {
        return false;
    }

    file << circuit.getConnection() << '\n';
    file << circuit.getVoltage() << '\n';
    file << circuit.getResistors().size() << '\n';

    for (const auto& resistor : circuit.getResistors()) {
        file << resistor.getName() << '\n';
        file << resistor.getResistance() << '\n';
    }

    return file.good();
}

bool CircuitFile::load(Circuit& circuit,
                       const std::string& filename) {
    std::ifstream file(filename.c_str());

    if (!file) {
        return false;
    }

    char connection;
    double voltage;
    std::size_t count;

    if (!(file >> connection >> voltage >> count)) {
        return false;
    }

    if ((connection != 'S' && connection != 's' &&
         connection != 'P' && connection != 'p') ||
        !std::isfinite(voltage) ||
        voltage < 0 || voltage > 1000000 ||
        count < 1 || count > 1000) {
        return false;
    }

    try {
        Circuit loaded(connection, voltage);
        std::set<std::string> names;

        for (std::size_t i = 0; i < count; ++i) {
            std::string name;
            double resistance;

            if (!(file >> name >> resistance)) {
                return false;
            }

            if (!names.insert(name).second) {
                return false;
            }

            loaded.addResistor(Resistor(name, resistance));
        }

        file >> std::ws;
        if (!file.eof()) {
            return false;
        }

        if (!loaded.isValid()) {
            return false;
        }

        circuit = loaded;
        return true;
    }
    catch (...) {
        return false;
    }
}
