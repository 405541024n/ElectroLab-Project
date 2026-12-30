#include "SeriesAnalysis.h"

#include <stdexcept>

#include <cmath>

AnalysisResult SeriesAnalysis::analyze(const Circuit& circuit) const {
    if (!circuit.isValid()) {
        throw std::invalid_argument("Invalid circuit.");
    }

    AnalysisResult result{};
    result.equivalentResistance = 0.0;

    for (const auto& resistor : circuit.getResistors()) {
        result.equivalentResistance += resistor.getResistance();
    }

    if (!std::isfinite(result.equivalentResistance) ||
        result.equivalentResistance <= 0.0) {
        throw std::overflow_error("Equivalent resistance overflow.");
    }

    result.totalCurrent =
        circuit.getVoltage() / result.equivalentResistance;

    result.totalPower =
        circuit.getVoltage() * result.totalCurrent;

    for (const auto& resistor : circuit.getResistors()) {
        ResistorResult item{};
        item.name = resistor.getName();
        item.current = result.totalCurrent;
        item.voltage =
            item.current * resistor.getResistance();
        item.power = item.voltage * item.current;

        result.resistorResults.push_back(item);
    }

    return result;
}