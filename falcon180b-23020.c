//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    double resistance;
    double capacitance;
    double voltage;
} Circuit;

void print_circuit(Circuit* circuit) {
    printf("Resistance: %.2lf\n", circuit->resistance);
    printf("Capacitance: %.2lf\n", circuit->capacitance);
    printf("Voltage: %.2lf\n", circuit->voltage);
}

void calculate_circuit(Circuit* circuit) {
    circuit->voltage = (circuit->resistance * circuit->voltage) + (1 / (2 * circuit->capacitance));
}

void simulate_circuit(Circuit* circuit) {
    srand(time(NULL));

    int i;
    for (i = 0; i < 10; i++) {
        double random_resistance = rand() % 1000 + 1;
        double random_capacitance = rand() % 1000 + 1;
        double random_voltage = rand() % 1000 + 1;

        Circuit new_circuit;
        new_circuit.resistance = random_resistance;
        new_circuit.capacitance = random_capacitance;
        new_circuit.voltage = random_voltage;

        calculate_circuit(&new_circuit);
        print_circuit(&new_circuit);
    }
}

int main() {
    Circuit circuit;
    circuit.resistance = 1000;
    circuit.capacitance = 1000;
    circuit.voltage = 5;

    simulate_circuit(&circuit);

    return 0;
}