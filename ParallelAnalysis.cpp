#include "ParallelAnalysis.h"

#include <stdexcept>

#include <cmath>


AnalysisResult ParallelAnalysis::analyze(const Circuit& circuit) const {
    if (!circuit.isValid()) {
        throw std::invalid_argument("Invalid circuit.");
    }

    AnalysisResult result{};

    long double conductanceSum = 0.0L;

    for (const auto& resistor : circuit.getResistors()) {
        conductanceSum +=
            1.0L / static_cast<long double>(resistor.getResistance());
    }

    if (!std::isfinite(conductanceSum) || conductanceSum <= 0.0L) {
        throw std::overflow_error("Invalid conductance.");
    }

    long double equivalent =
        1.0L / conductanceSum;

    if (!std::isfinite(equivalent) || equivalent <= 0.0L ||
        equivalent > 1000000000000.0L) {
        throw std::overflow_error("Invalid equivalent resistance.");
    }

    result.equivalentResistance = static_cast<double>(equivalent);

    result.totalCurrent =
        circuit.getVoltage() / result.equivalentResistance;

    result.totalPower =
        circuit.getVoltage() * result.totalCurrent;

    for (const auto& resistor : circuit.getResistors()) {
        ResistorResult item{};
        item.name = resistor.getName();
        item.voltage = circuit.getVoltage();
        item.current =
            item.voltage / resistor.getResistance();
        item.power = item.voltage * item.current;

        result.resistorResults.push_back(item);
    }

    return result;
}