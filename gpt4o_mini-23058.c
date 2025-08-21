//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int node1;
    int node2;
    double resistance; // Ohms
} Edge;

typedef struct {
    int id;
    double voltage; // Volts
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    Edge edges[MAX_EDGES];
    int node_count;
    int edge_count;
} Circuit;

void initialize_circuit(Circuit *circuit) {
    circuit->node_count = 0;
    circuit->edge_count = 0;
}

int add_node(Circuit *circuit, double voltage) {
    if (circuit->node_count >= MAX_NODES) {
        fprintf(stderr, "Maximum node limit reached.\n");
        return -1;
    }
    circuit->nodes[circuit->node_count].id = circuit->node_count;
    circuit->nodes[circuit->node_count].voltage = voltage;
    return circuit->node_count++;
}

int add_edge(Circuit *circuit, int node1, int node2, double resistance) {
    if (circuit->edge_count >= MAX_EDGES) {
        fprintf(stderr, "Maximum edge limit reached.\n");
        return -1;
    }
    circuit->edges[circuit->edge_count].node1 = node1;
    circuit->edges[circuit->edge_count].node2 = node2;
    circuit->edges[circuit->edge_count].resistance = resistance;
    return circuit->edge_count++;
}

double calculate_current(Circuit *circuit, int edge_index) {
    Edge edge = circuit->edges[edge_index];
    double voltage_diff = circuit->nodes[edge.node1].voltage - circuit->nodes[edge.node2].voltage;
    if (edge.resistance == 0) return 0;
    return voltage_diff / edge.resistance; // Ohm's Law: I = V/R
}

void print_circuit(Circuit *circuit) {
    printf("Circuit Details:\n");
    printf("Nodes:\n");
    for (int i = 0; i < circuit->node_count; i++) {
        printf("Node %d: Voltage = %.2f V\n", circuit->nodes[i].id, circuit->nodes[i].voltage);
    }
    printf("Edges:\n");
    for (int i = 0; i < circuit->edge_count; i++) {
        Edge edge = circuit->edges[i];
        printf("Edge %d: Node %d to Node %d, Resistance = %.2f Ohms\n", 
            i, edge.node1, edge.node2, edge.resistance);
    }
}

void simulate_circuit(Circuit *circuit) {
    printf("Simulating circuit...\n");
    for (int i = 0; i < circuit->edge_count; i++) {
        double current = calculate_current(circuit, i);
        printf("Current through edge %d: %.2f A\n", i, current);
    }
}

int main() {
    Circuit circuit;
    initialize_circuit(&circuit);

    // Adding nodes with random voltages
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        double random_voltage = ((double)rand() / RAND_MAX) * 10; // Voltage between 0 and 10V
        add_node(&circuit, random_voltage);
    }

    // Adding edges with random resistances
    for (int i = 0; i < 4; i++) {
        int node1 = rand() % circuit.node_count;
        int node2 = rand() % circuit.node_count;
        while (node1 == node2) {
            node2 = rand() % circuit.node_count; // Avoid self-loop
        }
        double random_resistance = ((double)rand() / RAND_MAX) * 10; // Resistance between 0 and 10 Ohms
        add_edge(&circuit, node1, node2, random_resistance);
    }

    print_circuit(&circuit);
    simulate_circuit(&circuit);

    return 0;
}