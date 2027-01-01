#include <iostream>

#include <limits>

#include <memory>

#include <string>

#include <cctype>

#include <exception>


#include "Circuit.h"

#include "Resistor.h"

#include "AnalysisFactory.h"

#include "Report.h"

#include "CircuitFile.h"


using namespace std;

bool readInt(const string& prompt, int& value) {
    cout << prompt;

    if (!(cin >> value)) {
        if (cin.eof()) return false;

        cout << "Invalid input.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    return true;
}

bool readDouble(const string& prompt, double& value) {
    cout << prompt;

    if (!(cin >> value)) {
        if (cin.eof()) return false;

        cout << "Invalid input.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    return true;
}

int main() {
    unique_ptr<Circuit> circuit;
    int choice = -1;

    do {
        cout << "\n========== ElectroLab ==========\n";
        cout << "1. New\n";
        cout << "2. Analyze\n";
        cout << "3. Save\n";
        cout << "4. Load\n";
        cout << "0. Exit\n";
        cout << "Select an option: ";

        if (!(cin >> choice)) {
            if (cin.eof()) break;

            cout << "Invalid input.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {

        case 1: {
            try {
                char connection;
                double voltage;
                int count;

                cout << "Connection type (S/P): ";
                if (!(cin >> connection)) {
                    if (cin.eof()) break;
                    cout << "Invalid input.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }

                connection = static_cast<char>(
                    toupper(static_cast<unsigned char>(connection))
                );

                if (connection != 'S' && connection != 'P') {
                    cout << "Invalid connection type.\n";
                    break;
                }

                if (!readDouble("Voltage (V): ", voltage)) {
                    break;
                }

                Circuit newCircuit(connection, voltage);

                if (!readInt("Number of resistors: ", count)) {
                    break;
                }

                if (count < 1 || count > 1000) {
                    cout << "Invalid resistor count.\n";
                    break;
                }

                bool inputValid = true;

                for (int i = 0; i < count; ++i) {
                    string name;
                    double resistance;

                    cout << "Resistor " << i + 1 << " name: ";

                    if (!(cin >> name)) {
                        inputValid = false;
                        break;
                    }

                    if (!readDouble("Resistance (Ohm): ", resistance)) {
                        inputValid = false;
                        break;
                    }

                    newCircuit.addResistor(
                        Resistor(name, resistance)
                    );
                }

                if (!inputValid) {
                    if (cin.eof()) break;
                    cout << "Circuit creation cancelled.\n";
                    break;
                }

                if (newCircuit.isValid()) {
                    circuit.reset(new Circuit(newCircuit));
                    cout << "Circuit created successfully.\n";
                }
            }
            catch (const exception& e) {
                cout << "Error: " << e.what() << '\n';
            }

            break;
        }

        case 2: {
            if (!circuit) {
                cout << "No circuit available. Create or load a circuit first.\n";
                break;
            }

            try {
                unique_ptr<AnalysisStrategy> analyzer =
                    AnalysisFactory::create(circuit->getConnection());

                if (!analyzer) {
                    cout << "Analysis strategy not available.\n";
                    break;
                }

                AnalysisResult result = analyzer->analyze(*circuit);
                Report::display(result);
            }
            catch (const exception& e) {
                cout << "Analysis error: " << e.what() << '\n';
            }

            break;
        }

        case 3: {
            if (!circuit) {
                cout << "No circuit available to save.\n";
                break;
            }

            if (CircuitFile::save(*circuit, "circuit.txt")) {
                cout << "Circuit saved successfully.\n";
            }
            else {
                cout << "Error saving circuit.\n";
            }

            break;
        }

        case 4: {
            try {
                Circuit loadedCircuit('S', 0);
                loadedCircuit.addResistor(Resistor("TEMP", 1));

                if (CircuitFile::load(loadedCircuit, "circuit.txt")) {
                    circuit.reset(new Circuit(loadedCircuit));
                    cout << "Circuit loaded successfully.\n";
                }
                else {
                    cout << "Error loading circuit. Previous circuit was preserved.\n";
                }
            }
            catch (const exception& e) {
                cout << "Load error: " << e.what() << '\n';
            }

            break;
        }

        case 0:
            cout << "Exiting ElectroLab...\n";
            break;

        default:
            cout << "Invalid menu option.\n";
        }

    } while (choice != 0);

    return 0;
}