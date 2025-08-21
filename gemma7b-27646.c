//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_CIRCUITS 4

typedef struct Circuit {
    double resistance;
    double capacitance;
    double inductance;
    double voltage;
    double current;
} Circuit;

Circuit circuits[NUM_CIRCUITS];

void simulate_circuit(Circuit *circuit) {
    double time = 0.0;
    double dt = 0.01;
    double voltage_source = circuit->voltage;
    double current_source = circuit->current;

    while (time < 1.0) {
        // Calculate voltage across the circuit
        double voltage = voltage_source - (circuit->resistance * current_source) / circuit->capacitance;

        // Calculate current flowing through the circuit
        double current = current_source * exp(-circuit->inductance * time / circuit->capacitance);

        // Update circuit values
        circuit->voltage = voltage;
        circuit->current = current;

        time += dt;
    }
}

int main() {
    // Initialize circuits
    for (int i = 0; i < NUM_CIRCUITS; i++) {
        circuits[i].resistance = 100.0;
        circuits[i].capacitance = 1.0;
        circuits[i].inductance = 0.1;
        circuits[i].voltage = 12.0;
        circuits[i].current = 2.0;
    }

    // Simulate each circuit
    for (int i = 0; i < NUM_CIRCUITS; i++) {
        simulate_circuit(&circuits[i]);
    }

    // Print circuit results
    for (int i = 0; i < NUM_CIRCUITS; i++) {
        printf("Circuit %d:\n", i + 1);
        printf("Voltage: %.2f V\n", circuits[i].voltage);
        printf("Current: %.2f A\n", circuits[i].current);
        printf("\n");
    }

    return 0;
}