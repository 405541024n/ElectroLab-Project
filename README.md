# ElectroLab


ElectroLab is a C++17 command-line application for analyzing ideal DC electrical circuits containing resistors.


## Features


- Create series and parallel resistor circuits.

- Calculate equivalent resistance.
- Calculate total current and total power.

- Calculate voltage, current, and power for each resistor.

- Validate circuit and resistor input data.
- Save circuits to a file.

- Load previously saved circuits.

- Preserve the previous valid circuit when a new circuit or file load fails.

- Display detailed analysis reports.


## Project Structure

```text
ElectroLab/
??? include/
?   ??? Resistor.h
?   ??? Circuit.h
?   ??? AnalysisStrategy.h
?   ??? SeriesAnalysis.h
?   ??? ParallelAnalysis.h
?   ??? AnalysisFactory.h
?   ??? Report.h
?   ??? CircuitFile.h
??? src/
?   ??? main.cpp
?   ??? Resistor.cpp
?   ??? Circuit.cpp
?   ??? SeriesAnalysis.cpp
?   ??? ParallelAnalysis.cpp
?   ??? Report.cpp
?   ??? CircuitFile.cpp
??? tests/
?   ??? test.cpp
??? docs/
?   ??? algorithm.md
??? screenshots/
??? README.md
??? circuit.txt