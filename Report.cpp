#include "Report.h"

#include <iomanip>

#include <iostream>


void Report::display(const AnalysisResult& result) {
    std::cout << "\n========== Analysis Report ==========\n";

    std::cout << std::fixed << std::setprecision(6);

    std::cout << "Equivalent Resistance: "
              << result.equivalentResistance << " Ohm\n";

    std::cout << "Total Current: "
              << result.totalCurrent << " A\n";

    std::cout << "Total Power: "
              << result.totalPower << " W\n";

    std::cout << "\n========== Resistor Details ==========\n";

    for (const auto& item : result.resistorResults) {
        std::cout << "\nResistor: " << item.name << '\n';

        std::cout << "Voltage: "
                  << item.voltage << " V\n";

        std::cout << "Current: "
                  << item.current << " A\n";

        std::cout << "Power: "
                  << item.power << " W\n";
    }

    std::cout << "======================================\n";
}