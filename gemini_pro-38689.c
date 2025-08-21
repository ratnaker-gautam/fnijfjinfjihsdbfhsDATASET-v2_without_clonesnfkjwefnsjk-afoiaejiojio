//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 100

typedef enum {
    Resistor,
    Capacitor,
    Inductor,
    VoltageSource,
    CurrentSource
} component_type;

typedef struct {
    component_type type;
    int node1;
    int node2;
    double value;
} component;

typedef struct {
    int num_nodes;
    int num_components;
    component components[MAX_COMPONENTS];
} circuit;

void add_component(circuit *c, component_type type, int node1, int node2, double value) {
    if (c->num_components == MAX_COMPONENTS) {
        fprintf(stderr, "Error: too many components\n");
        exit(1);
    }
    c->components[c->num_components].type = type;
    c->components[c->num_components].node1 = node1;
    c->components[c->num_components].node2 = node2;
    c->components[c->num_components].value = value;
    c->num_components++;
}

void print_circuit(circuit *c) {
    for (int i = 0; i < c->num_components; i++) {
        switch (c->components[i].type) {
            case Resistor:
                printf("Resistor: node1=%d, node2=%d, value=%lf\n",
                    c->components[i].node1, c->components[i].node2, c->components[i].value);
                break;
            case Capacitor:
                printf("Capacitor: node1=%d, node2=%d, value=%lf\n",
                    c->components[i].node1, c->components[i].node2, c->components[i].value);
                break;
            case Inductor:
                printf("Inductor: node1=%d, node2=%d, value=%lf\n",
                    c->components[i].node1, c->components[i].node2, c->components[i].value);
                break;
            case VoltageSource:
                printf("Voltage source: node1=%d, node2=%d, value=%lf\n",
                    c->components[i].node1, c->components[i].node2, c->components[i].value);
                break;
            case CurrentSource:
                printf("Current source: node1=%d, node2=%d, value=%lf\n",
                    c->components[i].node1, c->components[i].node2, c->components[i].value);
                break;
        }
    }
}

int main() {
    circuit c;
    c.num_nodes = 0;
    c.num_components = 0;

    // Add components to the circuit
    add_component(&c, Resistor, 1, 2, 100);
    add_component(&c, Capacitor, 2, 3, 10e-6);
    add_component(&c, Inductor, 3, 1, 10e-3);
    add_component(&c, VoltageSource, 1, 0, 10);
    add_component(&c, CurrentSource, 2, 0, 1e-3);

    // Print the circuit
    print_circuit(&c);

    return 0;
}