//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define constants
#define VOLTAGE_SOURCE_VOLTAGE 1.0
#define R 1.0
#define L 1.0e-6
#define C 1.0e-6

// Define circuit structure
typedef struct Circuit {
    double v[2];
    double i[2];
    double r, l, c;
} Circuit;

// Define helper functions
double integrator(Circuit *circuit, double dt, double previous_output) {
    double output = previous_output + circuit->i[1] * dt;
    circuit->i[1] = (circuit->v[1] - circuit->v[0]) / (circuit->r + 1.0 / (2.0 * M_PI * circuit->l * circuit->c)) - circuit->i[1];
    circuit->v[0] += circuit->i[1] * dt;
    return output;
}

void print_circuit_state(Circuit *circuit) {
    printf("Voltage source voltage: %.4f V\n", circuit->v[0]);
    printf("Inductor current: %.4f A\n", circuit->i[0]);
    printf("Capacitor voltage: %.4f V\n", circuit->v[1]);
    printf("Resistor voltage: %.4f V\n", circuit->v[0] - circuit->v[1]);
}

// Define main function
int main() {
    Circuit circuit = {0};
    double dt = 1e-6;
    double previous_integrator_output = 0;
    int steps = 1e6;

    // Initialize circuit
    circuit.v[0] = VOLTAGE_SOURCE_VOLTAGE;
    circuit.r = R;
    circuit.l = L;
    circuit.c = C;

    // Run simulation
    for (int i = 0; i < steps; i++) {
        double integrator_output = integrator(&circuit, dt, previous_integrator_output);
        previous_integrator_output = integrator_output;

        // Print circuit state every 10000 steps
        if (i % 10000 == 0) {
            printf("\nStep %d:\n", i);
            print_circuit_state(&circuit);
        }
    }

    return 0;
}