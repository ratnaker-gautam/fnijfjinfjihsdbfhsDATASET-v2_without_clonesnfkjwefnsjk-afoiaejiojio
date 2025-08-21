//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 50

typedef enum { RESISTOR, CAPACITOR, INDUCTOR } ComponentType;

typedef struct {
    ComponentType type;
    char name[MAX_NAME_LENGTH];
    double value; // For R: ohms, C: farads, L: henries
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void add_component(Circuit *circuit, ComponentType type, const char *name, double value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Circuit is full! Cannot add more components.\n");
        return;
    }
    circuit->components[circuit->count].type = type;
    strncpy(circuit->components[circuit->count].name, name, MAX_NAME_LENGTH);
    circuit->components[circuit->count].value = value;
    circuit->count++;
}

void display_circuit(const Circuit *circuit) {
    printf("Current Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        Component c = circuit->components[i];
        switch (c.type) {
            case RESISTOR:
                printf("Resistor: %s, Value: %.2f Ohms\n", c.name, c.value);
                break;
            case CAPACITOR:
                printf("Capacitor: %s, Value: %.2f Farads\n", c.name, c.value);
                break;
            case INDUCTOR:
                printf("Inductor: %s, Value: %.2f Henries\n", c.name, c.value);
                break;
        }
    }
}

double calculate_total_resistance(const Circuit *circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double calculate_total_capacitance(const Circuit *circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double calculate_total_inductance(const Circuit *circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

int main() {
    Circuit circuit;
    circuit.count = 0;

    // Adding components to circuit
    add_component(&circuit, RESISTOR, "R1", 100.0);
    add_component(&circuit, CAPACITOR, "C1", 0.01);
    add_component(&circuit, INDUCTOR, "L1", 0.05);
    add_component(&circuit, RESISTOR, "R2", 200.0);
    add_component(&circuit, CAPACITOR, "C2", 0.02);

    // Display the circuit
    display_circuit(&circuit);

    // Calculate total values
    double total_resistance = calculate_total_resistance(&circuit);
    double total_capacitance = calculate_total_capacitance(&circuit);
    double total_inductance = calculate_total_inductance(&circuit);

    // Output total values
    printf("\nTotal Resistance: %.2f Ohms\n", total_resistance);
    printf("Total Capacitance: %.2f Farads\n", total_capacitance);
    printf("Total Inductance: %.2f Henries\n", total_inductance);

    return 0;
}