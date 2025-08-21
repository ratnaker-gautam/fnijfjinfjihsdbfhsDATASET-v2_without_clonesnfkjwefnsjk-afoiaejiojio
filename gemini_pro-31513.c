//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node struct
typedef struct Node {
    char *name;
    int value;
    struct Node *next;
} Node;

// Circuit struct
typedef struct Circuit {
    char *name;
    int num_nodes;
    Node *nodes;
} Circuit;

// Create a new node
Node *create_node(char *name, int value) {
    Node *node = malloc(sizeof(Node));
    node->name = malloc(strlen(name) + 1);
    strcpy(node->name, name);
    node->value = value;
    node->next = NULL;
    return node;
}

// Create a new circuit
Circuit *create_circuit(char *name, int num_nodes) {
    Circuit *circuit = malloc(sizeof(Circuit));
    circuit->name = malloc(strlen(name) + 1);
    strcpy(circuit->name, name);
    circuit->num_nodes = num_nodes;
    circuit->nodes = NULL;
    return circuit;
}

// Add a node to a circuit
void add_node(Circuit *circuit, Node *node) {
    node->next = circuit->nodes;
    circuit->nodes = node;
}

// Simulate a circuit
void simulate_circuit(Circuit *circuit) {
    Node *node = circuit->nodes;
    while (node != NULL) {
        printf("%s = %d\n", node->name, node->value);
        node = node->next;
    }
}

// Free a node
void free_node(Node *node) {
    free(node->name);
    free(node);
}

// Free a circuit
void free_circuit(Circuit *circuit) {
    Node *node = circuit->nodes;
    while (node != NULL) {
        Node *next = node->next;
        free_node(node);
        node = next;
    }
    free(circuit->name);
    free(circuit);
}

// Main function
int main() {
    // Create a new circuit
    Circuit *circuit = create_circuit("My Circuit", 3);

    // Add nodes to the circuit
    add_node(circuit, create_node("A", 1));
    add_node(circuit, create_node("B", 2));
    add_node(circuit, create_node("C", 3));

    // Simulate the circuit
    simulate_circuit(circuit);

    // Free the circuit
    free_circuit(circuit);

    return 0;
}