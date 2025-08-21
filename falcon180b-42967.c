//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define circuit components
typedef struct {
    double resistance;
    double capacitance;
    double inductance;
} Component;

typedef struct {
    int num_nodes;
    Component *components;
} Circuit;

// Define circuit node
typedef struct {
    int index;
    double voltage;
    double current;
} Node;

// Define circuit solver
void solve_circuit(Circuit *circuit, Node *nodes) {
    // Initialize node voltages
    for (int i = 0; i < circuit->num_nodes; i++) {
        nodes[i].voltage = 0.0;
    }

    // Iterate through circuit components
    for (int i = 0; i < circuit->num_nodes; i++) {
        for (int j = 0; j < circuit->num_nodes; j++) {
            if (i!= j) {
                // Calculate voltage drop
                double voltage_drop = (nodes[j].voltage - nodes[i].voltage) / circuit->components[i].resistance;

                // Calculate current through component
                double current = voltage_drop / circuit->components[i].resistance;

                // Update node voltages
                nodes[i].voltage += voltage_drop;
                nodes[j].voltage -= voltage_drop;

                // Update node currents
                nodes[i].current += current;
                nodes[j].current -= current;
            }
        }
    }
}

// Define main program
int main() {
    // Define circuit components
    Component components[] = {
        {1.0, 0.0, 0.0},
        {0.0, 1.0, 0.0},
        {0.0, 0.0, 1.0}
    };

    // Define circuit nodes
    Node nodes[] = {
        {0, 0.0, 0.0},
        {1, 0.0, 0.0},
        {2, 0.0, 0.0}
    };

    // Define circuit
    Circuit circuit = {3, components};

    // Solve circuit
    solve_circuit(&circuit, nodes);

    // Print node voltages and currents
    printf("Node voltages:\n");
    for (int i = 0; i < circuit.num_nodes; i++) {
        printf("Node %d: %g V\n", i, nodes[i].voltage);
    }

    printf("\nNode currents:\n");
    for (int i = 0; i < circuit.num_nodes; i++) {
        printf("Node %d: %g A\n", i, nodes[i].current);
    }

    return 0;
}