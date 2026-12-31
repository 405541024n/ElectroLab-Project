#ifndef REPORT_H

#define REPORT_H


#include "AnalysisStrategy.h"

#include <iostream>


class Report {
public:
    static void display(const AnalysisResult& result);
};


#endif