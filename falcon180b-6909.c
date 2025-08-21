//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 1000

typedef struct {
    char name[10];
    double value;
    int node1;
    int node2;
} Component;

typedef struct {
    int num_nodes;
    int num_components;
    Component components[MAX_COMPONENTS];
} Circuit;

void add_component(Circuit* circuit) {
    int i;
    for (i = 0; i < circuit->num_components; i++) {
        if (strcmp(circuit->components[i].name, "") == 0) {
            strcpy(circuit->components[i].name, "R");
            circuit->components[i].value = 0;
            circuit->components[i].node1 = circuit->num_nodes - 1;
            circuit->components[i].node2 = circuit->num_nodes;
            circuit->num_nodes++;
            return;
        }
    }
    printf("Error: Maximum number of components reached.\n");
}

void delete_component(Circuit* circuit, int index) {
    int i;
    for (i = index; i < circuit->num_components - 1; i++) {
        strcpy(circuit->components[i].name, circuit->components[i + 1].name);
        circuit->components[i].value = circuit->components[i + 1].value;
        circuit->components[i].node1 = circuit->components[i + 1].node1;
        circuit->components[i].node2 = circuit->components[i + 1].node2;
    }
    circuit->num_components--;
}

void calculate_circuit(Circuit* circuit) {
    int i, j;
    for (i = 0; i < circuit->num_components; i++) {
        if (strcmp(circuit->components[i].name, "R") == 0) {
            circuit->components[i].value = 1 / (circuit->components[i].node2 - circuit->components[i].node1);
        }
        for (j = 0; j < circuit->num_nodes; j++) {
            if (j == circuit->components[i].node1) {
                circuit->components[i].value += circuit->components[i].value * j;
            }
            if (j == circuit->components[i].node2) {
                circuit->components[i].value -= circuit->components[i].value * j;
            }
        }
    }
}

int main() {
    Circuit circuit;
    circuit.num_nodes = 0;
    circuit.num_components = 0;

    add_component(&circuit);
    add_component(&circuit);
    add_component(&circuit);

    calculate_circuit(&circuit);

    return 0;
}