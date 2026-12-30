#ifndef SERIES_ANALYSIS_H

#define SERIES_ANALYSIS_H


#include "AnalysisStrategy.h"


class SeriesAnalysis : public AnalysisStrategy {
public:
    AnalysisResult analyze(const Circuit& circuit) const override;
};


#endif