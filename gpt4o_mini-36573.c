//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_CONNECTIONS 10

typedef struct Node {
    char name[10];
    double value;        // Voltage or current
    int connections[MAX_CONNECTIONS];
    int num_connections;
} Node;

typedef struct Circuit {
    Node nodes[MAX_NODES];
    int num_nodes;
} Circuit;

void init_circuit(Circuit* circuit) {
    circuit->num_nodes = 0;
}

void add_node(Circuit* circuit, const char* name, double value) {
    if (circuit->num_nodes < MAX_NODES) {
        Node* node = &circuit->nodes[circuit->num_nodes];
        strncpy(node->name, name, sizeof(node->name));
        node->value = value;
        node->num_connections = 0;
        circuit->num_nodes++;
    } else {
        printf("Error: Maximum number of nodes exceeded.\n");
    }
}

void connect_nodes(Node* a, Node* b) {
    if (a->num_connections < MAX_CONNECTIONS && b->num_connections < MAX_CONNECTIONS) {
        a->connections[a->num_connections++] = b - a;  // Store index in node array
        b->connections[b->num_connections++] = a - b;  // Store index in node array
    } else {
        printf("Error: Maximum number of connections exceeded.\n");
    }
}

void display_circuit(const Circuit* circuit) {
    printf("Circuit:\n");
    for (int i = 0; i < circuit->num_nodes; i++) {
        printf("Node %d: %s, Value: %.2f\n", i + 1, circuit->nodes[i].name, circuit->nodes[i].value);
        printf("  Connections: ");
        for (int j = 0; j < circuit->nodes[i].num_connections; j++) {
            int conn_index = circuit->nodes[i].connections[j];
            printf("%s ", circuit->nodes[conn_index].name);
        }
        printf("\n");
    }
}

double calculate_total_resistance(const Circuit* circuit) {
    double total_resistance = 0;
    for (int i = 0; i < circuit->num_nodes; i++) {
        if (circuit->nodes[i].value != 0) {  // Ignore voltage or current sources
            total_resistance += 1.0 / circuit->nodes[i].value;  // Calculate resistance
        }
    }
    return total_resistance > 0 ? 1.0 / total_resistance : INFINITY;
}

double calculate_total_current(const Circuit* circuit) {
    double total_current = 0;
    for (int i = 0; i < circuit->num_nodes; i++) {
        if (circuit->nodes[i].value > 0) {  // Only consider current sources
            total_current += circuit->nodes[i].value;  // Sum currents
        }
    }
    return total_current;
}

void simulate_circuit(Circuit* circuit) {
    double total_current = calculate_total_current(circuit);
    double total_resistance = calculate_total_resistance(circuit);

    if (total_resistance == INFINITY) {
        printf("Circuit is open. No current flows.\n");
    } else {
        double voltage_drop = total_current * total_resistance;
        printf("Total Current: %.2f A\n", total_current);
        printf("Total Resistance: %.2f Ohms\n", total_resistance);
        printf("Voltage Drop: %.2f V\n", voltage_drop);
    }
}

int main() {
    Circuit myCircuit;
    init_circuit(&myCircuit);

    add_node(&myCircuit, "R1", 5.0);    // Resistance = 5 Ohms
    add_node(&myCircuit, "R2", 10.0);   // Resistance = 10 Ohms
    add_node(&myCircuit, "I1", 2.0);    // Current source = 2 Amps
    add_node(&myCircuit, "V1", 0.0);    // Voltage source (ideal)

    connect_nodes(&myCircuit.nodes[0], &myCircuit.nodes[1]);  // R1 to R2
    connect_nodes(&myCircuit.nodes[0], &myCircuit.nodes[2]);  // R1 to I1
    connect_nodes(&myCircuit.nodes[1], &myCircuit.nodes[3]);  // R2 to V1

    display_circuit(&myCircuit);
    simulate_circuit(&myCircuit);

    return 0;
}