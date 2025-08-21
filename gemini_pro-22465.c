//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
    int num_nodes;
    int num_edges;
    int *nodes;
    int **edges;
    double *capacitances;
    double *inductances;
    double *resistances;
} circuit;

circuit *create_circuit(int num_nodes, int num_edges) {
    circuit *ckt = malloc(sizeof(circuit));
    ckt->num_nodes = num_nodes;
    ckt->num_edges = num_edges;
    ckt->nodes = malloc(num_nodes * sizeof(int));
    ckt->edges = malloc(num_edges * sizeof(int *));
    ckt->capacitances = malloc(num_edges * sizeof(double));
    ckt->inductances = malloc(num_edges * sizeof(double));
    ckt->resistances = malloc(num_edges * sizeof(double));
    return ckt;
}

void destroy_circuit(circuit *ckt) {
    free(ckt->nodes);
    for (int i = 0; i < ckt->num_edges; i++) {
        free(ckt->edges[i]);
    }
    free(ckt->edges);
    free(ckt->capacitances);
    free(ckt->inductances);
    free(ckt->resistances);
    free(ckt);
}

void add_node(circuit *ckt, int node) {
    ckt->nodes[ckt->num_nodes++] = node;
}

void add_edge(circuit *ckt, int node1, int node2, double capacitance, double inductance, double resistance) {
    ckt->edges[ckt->num_edges] = malloc(2 * sizeof(int));
    ckt->edges[ckt->num_edges][0] = node1;
    ckt->edges[ckt->num_edges][1] = node2;
    ckt->capacitances[ckt->num_edges] = capacitance;
    ckt->inductances[ckt->num_edges] = inductance;
    ckt->resistances[ckt->num_edges++] = resistance;
}

void print_circuit(circuit *ckt) {
    printf("Circuit:\n");
    printf("  Nodes: ");
    for (int i = 0; i < ckt->num_nodes; i++) {
        printf("%d ", ckt->nodes[i]);
    }
    printf("\n");
    printf("  Edges:\n");
    for (int i = 0; i < ckt->num_edges; i++) {
        printf("    %d -- %d (C=%f, L=%f, R=%f)\n", ckt->edges[i][0], ckt->edges[i][1], ckt->capacitances[i], ckt->inductances[i], ckt->resistances[i]);
    }
}

int main() {
    // Create a circuit with 5 nodes and 6 edges
    circuit *ckt = create_circuit(5, 6);

    // Add the nodes to the circuit
    for (int i = 0; i < 5; i++) {
        add_node(ckt, i);
    }

    // Add the edges to the circuit
    add_edge(ckt, 0, 1, 1e-6, 1e-3, 1e3);
    add_edge(ckt, 1, 2, 2e-6, 2e-3, 2e3);
    add_edge(ckt, 2, 3, 3e-6, 3e-3, 3e3);
    add_edge(ckt, 3, 4, 4e-6, 4e-3, 4e3);
    add_edge(ckt, 4, 0, 5e-6, 5e-3, 5e3);
    add_edge(ckt, 2, 4, 6e-6, 6e-3, 6e3);

    // Print the circuit
    print_circuit(ckt);

    // Destroy the circuit
    destroy_circuit(ckt);

    return 0;
}