//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

// Define the component types
typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE
} ComponentType;

// Struct for a circuit component
typedef struct {
    ComponentType type;
    double value;   // For resistors: R in ohms, capacitors: C in farads, inductors: L in henries, voltage/current sources: value in volts/amperes
    double voltage;  // Voltage across the component
    double current;  // Current through the component
} Component;

// Circuit simulator that holds components
typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

// Function declarations
void add_resistor(Circuit *circuit, double resistance);
void add_capacitor(Circuit *circuit, double capacitance);
void add_inductor(Circuit *circuit, double inductance);
void add_vsource(Circuit *circuit, double voltage);
void add_csource(Circuit *circuit, double current);
void simulate_circuit(Circuit *circuit);
void print_results(Circuit *circuit);
double calculate_total_resistance(Circuit *circuit);
double calculate_total_capacitance(Circuit *circuit);
double calculate_total_inductance(Circuit *circuit);

int main() {
    Circuit circuit;
    circuit.count = 0;

    // Adding components to the circuit
    add_resistor(&circuit, 100);
    add_capacitor(&circuit, 0.001);
    add_inductor(&circuit, 0.01);
    add_vsource(&circuit, 5);
    add_csource(&circuit, 0.1);

    simulate_circuit(&circuit);
    print_results(&circuit);

    return 0;
}

void add_resistor(Circuit *circuit, double resistance) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = RESISTOR;
        circuit->components[circuit->count].value = resistance;
        circuit->count++;
    }
}

void add_capacitor(Circuit *circuit, double capacitance) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = CAPACITOR;
        circuit->components[circuit->count].value = capacitance;
        circuit->count++;
    }
}

void add_inductor(Circuit *circuit, double inductance) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = INDUCTOR;
        circuit->components[circuit->count].value = inductance;
        circuit->count++;
    }
}

void add_vsource(Circuit *circuit, double voltage) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = VOLTAGE_SOURCE;
        circuit->components[circuit->count].value = voltage;
        circuit->count++;
    }
}

void add_csource(Circuit *circuit, double current) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = CURRENT_SOURCE;
        circuit->components[circuit->count].value = current;
        circuit->count++;
    }
}

void simulate_circuit(Circuit *circuit) {
    double totalResistance = calculate_total_resistance(circuit);
    double totalCapacitance = calculate_total_capacitance(circuit);
    double totalInductance = calculate_total_inductance(circuit);
    
    for (int i = 0; i < circuit->count; i++) {
        switch (circuit->components[i].type) {
            case RESISTOR:
                circuit->components[i].current = circuit->components[i].value / totalResistance; // Ohm's Law
                circuit->components[i].voltage = circuit->components[i].current * circuit->components[i].value; // V = IR
                break;
            case CAPACITOR:
                circuit->components[i].voltage = totalCapacitance / circuit->components[i].value; // Voltage across capacitor
                circuit->components[i].current = circuit->components[i].value * circuit->components[i].voltage; // I = C * dV/dt
                break;
            case INDUCTOR:
                circuit->components[i].voltage = totalInductance * circuit->components[i].current; // V = L * di/dt
                break;
            case VOLTAGE_SOURCE:
                circuit->components[i].voltage = circuit->components[i].value; // The supplied voltage
                circuit->components[i].current = circuit->components[i].value / totalResistance; // Assuming a simple circuit
                break;
            case CURRENT_SOURCE:
                circuit->components[i].current = circuit->components[i].value; // The supplied current
                // Assuming the components are in parallel for simplicity
                circuit->components[i].voltage = circuit->components[i].current * totalResistance; // V = IR
                break;
            default:
                break;
        }
    }
}

void print_results(Circuit *circuit) {
    for (int i = 0; i < circuit->count; i++) {
        printf("Component %d: Type: %d, Value: %.2f, Voltage: %.2f, Current: %.2f\n", 
               i + 1, circuit->components[i].type, circuit->components[i].value, 
               circuit->components[i].voltage, circuit->components[i].current);
    }
}

double calculate_total_resistance(Circuit *circuit) {
    double total = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double calculate_total_capacitance(Circuit *circuit) {
    double total = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double calculate_total_inductance(Circuit *circuit) {
    double total = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}