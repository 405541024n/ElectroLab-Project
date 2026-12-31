#ifndef CIRCUIT_FILE_H
#define CIRCUIT_FILE_H


#include "Circuit.h"

#include <string>


class CircuitFile {
public:
    static bool save(const Circuit& circuit,
                     const std::string& filename);

    static bool load(Circuit& circuit,
                     const std::string& filename);
};


#endif