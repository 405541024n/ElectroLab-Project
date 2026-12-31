#ifndef ANALYSIS_FACTORY_H

#define ANALYSIS_FACTORY_H


#include "AnalysisStrategy.h"

#include "SeriesAnalysis.h"

#include "ParallelAnalysis.h"

#include <memory>


class AnalysisFactory {
public:
    static std::unique_ptr<AnalysisStrategy> create(char connection) {
        if (connection == 'S' || connection == 's') {
            return std::unique_ptr<AnalysisStrategy>(
                new SeriesAnalysis()
            );
        }

        if (connection == 'P' || connection == 'p') {
            return std::unique_ptr<AnalysisStrategy>(
                new ParallelAnalysis()
            );
        }

        return nullptr;
    }
};


#endif