//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_CIRCUITS 100
#define MAX_NODES 100
#define MAX_COMPONENTS 100

typedef enum { RESISTOR, CAPACITOR, INDUCTOR, VOLTAGE_SOURCE, CURRENT_SOURCE } ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    int node1;
    int node2;
    double value; // Ohms for resistors, Farads for capacitors, Henries for inductors, Volts for sources, Amperes for current sources
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void add_component(Circuit *circuit, ComponentType type, const char *name, int node1, int node2, double value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Maximum components reached, cannot add more.\n");
        return;
    }
    Component new_component;
    new_component.type = type;
    strncpy(new_component.name, name, sizeof(new_component.name));
    new_component.node1 = node1;
    new_component.node2 = node2;
    new_component.value = value;
    
    circuit->components[circuit->count++] = new_component;
}

void print_circuit(const Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        Component cmp = circuit->components[i];
        switch (cmp.type) {
            case RESISTOR:
                printf("R (%s): %d - %d @ %.2f Ohms\n", cmp.name, cmp.node1, cmp.node2, cmp.value);
                break;
            case CAPACITOR:
                printf("C (%s): %d - %d @ %.2f Farads\n", cmp.name, cmp.node1, cmp.node2, cmp.value);
                break;
            case INDUCTOR:
                printf("L (%s): %d - %d @ %.2f Henrys\n", cmp.name, cmp.node1, cmp.node2, cmp.value);
                break;
            case VOLTAGE_SOURCE:
                printf("V (%s): %d - %d @ %.2f Volts\n", cmp.name, cmp.node1, cmp.node2, cmp.value);
                break;
            case CURRENT_SOURCE:
                printf("I (%s): %d - %d @ %.2f Amps\n", cmp.name, cmp.node1, cmp.node2, cmp.value);
                break;
        }
    }
}

void simulate_circuit(const Circuit *circuit) {
    printf("Simulating Circuit...\n");
    // This is a placeholder for actual circuit simulation logic.
    // A real simulator would involve solving systems of equations based on Kirchhoff's laws.
    for (int i = 0; i < circuit->count; i++) {
        Component cmp = circuit->components[i];
        printf("Simulating %s...\n", cmp.name);
        // Simulating different behavior based on component type (for now just printing).
    }
    printf("Simulation Complete!\n");
}

int main() {
    Circuit circuit;
    circuit.count = 0;

    add_component(&circuit, RESISTOR, "R1", 1, 0, 100.0);
    add_component(&circuit, CAPACITOR, "C1", 1, 0, 0.001);
    add_component(&circuit, INDUCTOR, "L1", 0, 2, 0.5);
    add_component(&circuit, VOLTAGE_SOURCE, "V1", 2, 0, 10.0);
    add_component(&circuit, CURRENT_SOURCE, "I1", 1, 2, 0.01);

    print_circuit(&circuit);
    simulate_circuit(&circuit);

    return 0;
}