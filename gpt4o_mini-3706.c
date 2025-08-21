//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
} ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    double value; // ohms for resistor, farads for capacitor, henries for inductor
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
    snprintf(circuit->components[circuit->count].name, 20, "%s", name);
    circuit->components[circuit->count].value = value;
    circuit->count++;
}

void display_circuit(Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        Component c = circuit->components[i];
        const char *type_str = (c.type == RESISTOR) ? "Resistor" : 
                               (c.type == CAPACITOR) ? "Capacitor" : 
                               "Inductor";
        printf("%s: %s with value %.2f\n", type_str, c.name, c.value);
    }
}

double total_resistance(Circuit *circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double total_capacitance(Circuit *circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double total_inductance(Circuit *circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

void simulate_circuit(Circuit *circuit) {
    printf("\nCircuit Simulation Results:\n");
    double total_res = total_resistance(circuit);
    double total_cap = total_capacitance(circuit);
    double total_ind = total_inductance(circuit);
    
    printf("Total Resistance: %.2f ohms\n", total_res);
    printf("Total Capacitance: %.6f farads\n", total_cap);
    printf("Total Inductance: %.6f henries\n", total_ind);
}

int main() {
    Circuit myCircuit;
    myCircuit.count = 0;

    add_component(&myCircuit, RESISTOR, "R1", 100.0);
    add_component(&myCircuit, CAPACITOR, "C1", 0.001);
    add_component(&myCircuit, INDUCTOR, "L1", 0.005);
    add_component(&myCircuit, RESISTOR, "R2", 200.0);
    add_component(&myCircuit, CAPACITOR, "C2", 0.0005);

    display_circuit(&myCircuit);
    simulate_circuit(&myCircuit);

    return 0;
}