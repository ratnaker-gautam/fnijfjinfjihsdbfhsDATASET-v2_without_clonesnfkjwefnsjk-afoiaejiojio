//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX_COMPONENTS 100

typedef struct {
    char type; // 'R' for Resistor, 'C' for Capacitor, 'L' for Inductor
    double value; // Value of the component (Ohms for R, Farads for C, Henrys for L)
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void add_component(Circuit *circuit, char type, double value) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = type;
        circuit->components[circuit->count].value = value;
        circuit->count++;
    } else {
        printf("Error: Maximum components reached.\n");
    }
}

double compute_resistance(Circuit *circuit) {
    double total_resistance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == 'R') {
            total_resistance += circuit->components[i].value;
        }
    }
    return total_resistance;
}

double compute_capacitance(Circuit *circuit) {
    double total_capacitance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == 'C') {
            total_capacitance += circuit->components[i].value;
        }
    }
    return total_capacitance;
}

double compute_inductance(Circuit *circuit) {
    double total_inductance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == 'L') {
            total_inductance += circuit->components[i].value;
        }
    }
    return total_inductance;
}

void display_circuit(Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        printf("Type: %c, Value: %.2f\n", circuit->components[i].type, circuit->components[i].value);
    }
}

int main() {
    Circuit myCircuit;
    myCircuit.count = 0;

    add_component(&myCircuit, 'R', 10.0); // 10 Ohms resistor
    add_component(&myCircuit, 'R', 20.0); // 20 Ohms resistor
    add_component(&myCircuit, 'C', 0.001); // 1 mF capacitor
    add_component(&myCircuit, 'L', 0.5); // 0.5 H inductor
    add_component(&myCircuit, 'R', 30.0); // 30 Ohms resistor

    display_circuit(&myCircuit);

    double total_resistance = compute_resistance(&myCircuit);
    double total_capacitance = compute_capacitance(&myCircuit);
    double total_inductance = compute_inductance(&myCircuit);

    printf("Total Resistance: %.2f Ohms\n", total_resistance);
    printf("Total Capacitance: %.6f Farads\n", total_capacitance);
    printf("Total Inductance: %.2f Henrys\n", total_inductance);

    // Simulate adding more components
    for(int i = 0; i < 3; i++) {
        add_component(&myCircuit, 'R', rand() % 50 + 1); // Random resistors
    }

    printf("\nAfter adding random resistors:\n");
    display_circuit(&myCircuit);
    total_resistance = compute_resistance(&myCircuit);
    printf("New Total Resistance: %.2f Ohms\n", total_resistance);

    return 0;
}