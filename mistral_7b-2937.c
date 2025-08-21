//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define VSOURCE 1.0
#define R 1000.0
#define C 1.0e-6
#define TIMESTEP 1.0e-9
#define TIME_END 1.0e-3
typedef struct {
    double state;
    double last_input;
} Capacitor;
typedef struct {
    double input;
    double output;
} VoltageSource;
typedef struct Circuit {
    VoltageSource vsource;
    Capacitor c;
    double r;
} Circuit;
void circuit_step(Circuit* circuit) {
    double input = circuit->vsource.input;
    double output = input - circuit->r * (circuit->c.state - input) / TIMESTEP;
    double charge = (input - circuit->c.last_input) / TIMESTEP;
    circuit->c.state += charge;
    circuit->c.last_input = input;
    circuit->vsource.output = output;
}
int main() {
    Circuit circuit = {
        .vsource = {
            .input = VSOURCE,
            .output = 0.0
        },
        .c = {
            .state = 0.0,
            .last_input = 0.0
        },
        .r = R
    };
    double time = 0.0;
    int steps = TIME_END / TIMESTEP;
    for (int i = 0; i < steps; i++) {
        circuit_step(&circuit);
        time += TIMESTEP;
        printf("%.12f %.12f\n", time, circuit.vsource.output);
    }
    return 0;
}