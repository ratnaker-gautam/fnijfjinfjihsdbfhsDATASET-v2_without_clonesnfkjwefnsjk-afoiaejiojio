//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 10

typedef enum { RESISTOR, CAPACITOR, INDUCTOR, VOLTAGE_SOURCE, CURRENT_SOURCE } ComponentType;

typedef struct {
    ComponentType type;
    double value;
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int component_count;
} Circuit;

void add_component(Circuit *circuit, ComponentType type, double value) {
    if (circuit->component_count >= MAX_COMPONENTS) {
        printf("Circuit component limit reached.\n");
        return;
    }
    circuit->components[circuit->component_count].type = type;
    circuit->components[circuit->component_count].value = value;
    circuit->component_count++;
}

void display_circuit(const Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->component_count; i++) {
        const Component *c = &circuit->components[i];
        switch (c->type) {
            case RESISTOR:
                printf("Resistor: %.2f Ohm\n", c->value);
                break;
            case CAPACITOR:
                printf("Capacitor: %.2f Farad\n", c->value);
                break;
            case INDUCTOR:
                printf("Inductor: %.2f Henry\n", c->value);
                break;
            case VOLTAGE_SOURCE:
                printf("Voltage Source: %.2f Volt\n", c->value);
                break;
            case CURRENT_SOURCE:
                printf("Current Source: %.2f Amp\n", c->value);
                break;
            default:
                printf("Unknown component.\n");
        }
    }
}

double calculate_total_resistance(const Circuit *circuit) {
    double total_resistance = 0;
    for (int i = 0; i < circuit->component_count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total_resistance += circuit->components[i].value;
        }
    }
    return total_resistance;
}

double calculate_total_capacitance(const Circuit *circuit) {
    double total_capacitance = 0;
    for (int i = 0; i < circuit->component_count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            total_capacitance += circuit->components[i].value;
        }
    }
    return total_capacitance;
}

double calculate_total_inductance(const Circuit *circuit) {
    double total_inductance = 0;
    for (int i = 0; i < circuit->component_count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            total_inductance += circuit->components[i].value;
        }
    }
    return total_inductance;
}

void simulate_circuit(const Circuit *circuit) {
    double total_resistance = calculate_total_resistance(circuit);
    double total_capacitance = calculate_total_capacitance(circuit);
    double total_inductance = calculate_total_inductance(circuit);

    printf("\nSimulation Results:\n");
    printf("Total Resistance: %.2f Ohm\n", total_resistance);
    printf("Total Capacitance: %.2f Farad\n", total_capacitance);
    printf("Total Inductance: %.2f Henry\n", total_inductance);
}

int main() {
    Circuit myCircuit;
    myCircuit.component_count = 0;

    add_component(&myCircuit, RESISTOR, 100.0);
    add_component(&myCircuit, CAPACITOR, 0.001);
    add_component(&myCircuit, INDUCTOR, 0.01);
    add_component(&myCircuit, VOLTAGE_SOURCE, 5.0);
    add_component(&myCircuit, CURRENT_SOURCE, 0.5);

    display_circuit(&myCircuit);
    simulate_circuit(&myCircuit);

    return 0;
}