//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
    int num_nodes;
    int num_edges;
    complex double *nodes;
    int *edges;
} Circuit;

Circuit *new_circuit(int num_nodes, int num_edges) {
    Circuit *circuit = malloc(sizeof(Circuit));
    circuit->num_nodes = num_nodes;
    circuit->num_edges = num_edges;
    circuit->nodes = malloc(num_nodes * sizeof(complex double));
    circuit->edges = malloc(num_edges * sizeof(int));
    return circuit;
}

void free_circuit(Circuit *circuit) {
    free(circuit->nodes);
    free(circuit->edges);
    free(circuit);
}

void print_circuit(Circuit *circuit) {
    printf("Circuit with %d nodes and %d edges:\n", circuit->num_nodes, circuit->num_edges);
    for (int i = 0; i < circuit->num_nodes; i++) {
        printf("Node %d: %f + %f i\n", i, creal(circuit->nodes[i]), cimag(circuit->nodes[i]));
    }
    for (int i = 0; i < circuit->num_edges; i++) {
        printf("Edge %d: %d -> %d\n", i, circuit->edges[2 * i], circuit->edges[2 * i + 1]);
    }
}

int main() {
    // Create a new circuit with 5 nodes and 7 edges.
    Circuit *circuit = new_circuit(5, 7);

    // Set the values of the nodes.
    circuit->nodes[0] = 1.0 + 2.0i;
    circuit->nodes[1] = 3.0 - 4.0i;
    circuit->nodes[2] = 5.0 + 6.0i;
    circuit->nodes[3] = 7.0 - 8.0i;
    circuit->nodes[4] = 9.0 + 10.0i;

    // Set the edges.
    circuit->edges[0] = 0;
    circuit->edges[1] = 1;
    circuit->edges[2] = 1;
    circuit->edges[3] = 2;
    circuit->edges[4] = 2;
    circuit->edges[5] = 3;
    circuit->edges[6] = 3;
    circuit->edges[7] = 4;
    circuit->edges[8] = 4;
    circuit->edges[9] = 0;

    // Print the circuit.
    print_circuit(circuit);

    // Free the circuit.
    free_circuit(circuit);

    return 0;
}