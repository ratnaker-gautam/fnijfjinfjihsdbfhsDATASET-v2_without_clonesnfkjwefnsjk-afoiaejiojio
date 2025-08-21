//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef struct {
    char type; // 'R' for resistor, 'C' for capacitor, 'L' for inductor
    double value; // Value of the component (could be resistance in ohms, capacitance in farads, or inductance in henries)
} Component;

typedef struct {
    double voltage; // Voltage in volts supplied by the source
} VoltageSource;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
    VoltageSource source;
} Circuit;

void addComponent(Circuit *circuit, char type, double value) {
    if (circuit->componentCount >= MAX_COMPONENTS) {
        printf("Error: Maximum component limit reached.\n");
        return;
    }
    circuit->components[circuit->componentCount].type = type;
    circuit->components[circuit->componentCount].value = value;
    circuit->componentCount++;
}

void setVoltageSource(Circuit *circuit, double voltage) {
    circuit->source.voltage = voltage;
}

double calculateTotalResistance(Circuit *circuit) {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (circuit->components[i].type == 'R') {
            totalResistance += circuit->components[i].value;
        }
    }
    return totalResistance;
}

double calculateTotalCapacitance(Circuit *circuit) {
    double totalCapacitance = 0.0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (circuit->components[i].type == 'C') {
            totalCapacitance += 1 / circuit->components[i].value; // For capacitors in parallel
        }
    }
    return (totalCapacitance > 0) ? 1 / totalCapacitance : 0; // Avoid division by zero
}

double calculateTotalInductance(Circuit *circuit) {
    double totalInductance = 0.0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (circuit->components[i].type == 'L') {
            totalInductance += circuit->components[i].value; // For inductors in series
        }
    }
    return totalInductance;
}

void simulateCircuit(Circuit *circuit) {
    double totalResistance = calculateTotalResistance(circuit);
    double totalCapacitance = calculateTotalCapacitance(circuit);
    double totalInductance = calculateTotalInductance(circuit);

    printf("Circuit Simulation Results:\n");
    printf("Total Resistance: %.2f Ohms\n", totalResistance);
    printf("Total Capacitance: %.6f Farads\n", totalCapacitance);
    printf("Total Inductance: %.6f Henries\n", totalInductance);

    if (totalResistance > 0) {
        double current = circuit->source.voltage / totalResistance;
        printf("Current through the circuit: %.2f Amperes\n", current);
    } else {
        printf("Warning: Infinite current (short circuit scenario)\n");
    }

    if (totalCapacitance > 0) {
        double timeConstant = totalResistance * totalCapacitance;
        printf("Time Constant (RC time): %.6f seconds\n", timeConstant);
    }

    if (totalInductance > 0) {
        double inductiveTimeConstant = totalInductance / totalResistance;
        printf("Inductive Time Constant (L/R time): %.6f seconds\n", inductiveTimeConstant);
    }
}

int main() {
    Circuit circuit;
    circuit.componentCount = 0;
    setVoltageSource(&circuit, 10.0); // Set up a 10V voltage source

    // Add components
    addComponent(&circuit, 'R', 100.0); // 100 Ohm resistor
    addComponent(&circuit, 'C', 0.001); // 1 mF capacitor
    addComponent(&circuit, 'L', 0.01); // 10 mH inductor

    // Simulate the circuit
    simulateCircuit(&circuit);
    
    return 0;
}