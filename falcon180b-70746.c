//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double resistance;
    double capacitance;
    double inductance;
} Circuit;

void init_circuit(Circuit *c) {
    c->resistance = 0;
    c->capacitance = 0;
    c->inductance = 0;
}

void add_resistance(Circuit *c, double resistance) {
    c->resistance += resistance;
}

void add_capacitance(Circuit *c, double capacitance) {
    c->capacitance += capacitance;
}

void add_inductance(Circuit *c, double inductance) {
    c->inductance += inductance;
}

double calculate_resistance(Circuit *c) {
    return c->resistance;
}

double calculate_capacitance(Circuit *c) {
    return c->capacitance;
}

double calculate_inductance(Circuit *c) {
    return c->inductance;
}

int main() {
    srand(time(NULL));
    Circuit c;
    init_circuit(&c);

    int num_components = rand() % 10 + 1;
    for (int i = 0; i < num_components; i++) {
        int component_type = rand() % 3;
        if (component_type == 0) {
            double resistance = rand() % 1000 + 1;
            add_resistance(&c, resistance);
        } else if (component_type == 1) {
            double capacitance = rand() % 1000 + 1;
            add_capacitance(&c, capacitance);
        } else if (component_type == 2) {
            double inductance = rand() % 1000 + 1;
            add_inductance(&c, inductance);
        }
    }

    printf("Total resistance: %lf\n", calculate_resistance(&c));
    printf("Total capacitance: %lf\n", calculate_capacitance(&c));
    printf("Total inductance: %lf\n", calculate_inductance(&c));

    return 0;
}