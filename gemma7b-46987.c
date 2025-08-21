//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_CIRCUITS 5

typedef struct Circuit {
    double resistance;
    double capacitance;
    double inductance;
    double voltage;
    double current;
} Circuit;

void simulateCircuit(Circuit *circuit) {
    double time = 0.0;
    double timeStep = 0.01;
    double voltageSource = circuit->voltage;
    double currentSource = circuit->current;

    // Calculate the time constant for the circuit
    double timeConstant = circuit->resistance * circuit->capacitance;

    // Calculate the voltage across the capacitor
    double voltageAcrossCapacitor = voltageSource * (1 - exp(-time / timeConstant));

    // Calculate the current flowing through the circuit
    double currentFlowingThroughCircuit = currentSource * exp(-time / timeConstant);

    // Update the circuit's voltage and current
    circuit->voltage = voltageAcrossCapacitor;
    circuit->current = currentFlowingThroughCircuit;

    // Increment time
    time += timeStep;
}

int main() {
    Circuit circuits[NUM_CIRCUITS];

    // Create and initialize the circuits
    for (int i = 0; i < NUM_CIRCUITS; i++) {
        circuits[i].resistance = 1000.0 + i;
        circuits[i].capacitance = 1.0 + i;
        circuits[i].inductance = 0.1 + i;
        circuits[i].voltage = 12.0 - i;
        circuits[i].current = 2.0 + i;
    }

    // Simulate each circuit
    for (int i = 0; i < NUM_CIRCUITS; i++) {
        simulateCircuit(&circuits[i]);
    }

    // Print the results
    for (int i = 0; i < NUM_CIRCUITS; i++) {
        printf("Circuit %d:\n", i + 1);
        printf("Voltage: %.2f V\n", circuits[i].voltage);
        printf("Current: %.2f A\n", circuits[i].current);
        printf("\n");
    }

    return 0;
}