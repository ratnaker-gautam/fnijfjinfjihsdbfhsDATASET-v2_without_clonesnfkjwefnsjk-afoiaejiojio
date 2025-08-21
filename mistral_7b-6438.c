//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define PI M_PI

typedef struct {
    double R;
    double L;
    double C;
} Component;

typedef struct {
    Component r;
    Component l;
    Component c;
    complex voltage_source;
    complex capacitor_voltage;
    complex inductor_current;
} Circuit;

Circuit create_circuit(double R, double L, double C, complex voltage) {
    Circuit circuit;
    circuit.r.R = R;
    circuit.l.L = L;
    circuit.c.C = C;
    circuit.voltage_source = voltage;
    circuit.capacitor_voltage = 0;
    circuit.inductor_current = 0;
    return circuit;
}

void simulate_step(Circuit *circuit, double time_step) {
    complex I_L = circuit->inductor_current;
    complex V_R = circuit->r.R * I_L;
    complex I_C = (circuit->voltage_source - circuit->capacitor_voltage) / circuit->c.C;
    complex V_C = circuit->c.C * I_C;
    complex V_L = circuit->l.L * I_L + V_R;

    circuit->capacitor_voltage += I_C * time_step;
    circuit->inductor_current += (V_L - V_R) / circuit->l.L * time_step;
}

void print_state(Circuit circuit) {
    printf("Time: %f, Capacitor voltage: %f + %fi, Inductor current: %f + %fi, Resistor voltage: %f + %fi\n",
        creal(circuit.capacitor_voltage), cimag(circuit.capacitor_voltage),
        creal(circuit.inductor_current), cimag(circuit.inductor_current),
        creal(circuit.r.R * circuit.inductor_current), cimag(circuit.r.R * circuit.inductor_current)
    );
}

int main() {
    double R = 1.0;
    double L = 0.1;
    double C = 0.01;
    complex voltage = 1.0 + I * PI; // 1V, 1A peak sinusoidal voltage source

    Circuit circuit = create_circuit(R, L, C, voltage);

    for (double time = 0; time < 10; time += 0.001) {
        simulate_step(&circuit, 0.001);
        print_state(circuit);
    }

    return 0;
}