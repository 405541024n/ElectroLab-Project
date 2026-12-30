#ifndef PARALLEL_ANALYSIS_H

#define PARALLEL_ANALYSIS_H


#include "AnalysisStrategy.h"


class ParallelAnalysis : public AnalysisStrategy {
public:
    AnalysisResult analyze(const Circuit& circuit) const override;
};


#endif