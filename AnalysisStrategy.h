#ifndef ANALYSIS_STRATEGY_H

#define ANALYSIS_STRATEGY_H


#include "Circuit.h"

#include <vector>

#include <string>


struct ResistorResult {
    std::string name;
    double voltage;
    double current;
    double power;
};

struct AnalysisResult {
    double equivalentResistance;
    double totalCurrent;
    double totalPower;
    std::vector<ResistorResult> resistorResults;
};

class AnalysisStrategy {
public:
    virtual ~AnalysisStrategy() = default;

    virtual AnalysisResult analyze(const Circuit& circuit) const = 0;
};


#endif