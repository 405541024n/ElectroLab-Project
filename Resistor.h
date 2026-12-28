#ifndef RESISTOR_H

#define RESISTOR_H


#include <string>

#include <stdexcept>


class Resistor {
private:
    std::string name;
    double resistance;

public:
    Resistor(const std::string& name, double resistance);

    std::string getName() const;
    double getResistance() const;
};


#endif