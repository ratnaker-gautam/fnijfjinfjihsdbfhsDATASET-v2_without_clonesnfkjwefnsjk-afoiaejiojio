//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define MAX_CIRCUIT_SIZE 100

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR
} component_type;

typedef struct {
    component_type type;
    double value;
} component;

typedef struct {
    int num_components;
    component components[MAX_CIRCUIT_SIZE];
} circuit;

void print_circuit(circuit *c) {
    for (int i = 0; i < c->num_components; i++) {
        switch (c->components[i].type) {
            case RESISTOR:
                printf("Resistor: %f ohms\n", c->components[i].value);
                break;
            case CAPACITOR:
                printf("Capacitor: %f farads\n", c->components[i].value);
                break;
            case INDUCTOR:
                printf("Inductor: %f henrys\n", c->components[i].value);
                break;
        }
    }
}

int main() {
    // Create a new circuit
    circuit c;
    c.num_components = 0;

    // Add a resistor to the circuit
    component resistor;
    resistor.type = RESISTOR;
    resistor.value = 100;
    c.components[c.num_components++] = resistor;

    // Add a capacitor to the circuit
    component capacitor;
    capacitor.type = CAPACITOR;
    capacitor.value = 10e-6;
    c.components[c.num_components++] = capacitor;

    // Add an inductor to the circuit
    component inductor;
    inductor.type = INDUCTOR;
    inductor.value = 10e-3;
    c.components[c.num_components++] = inductor;

    // Print the circuit
    printf("Circuit:\n");
    print_circuit(&c);

    return 0;
}