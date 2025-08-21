//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_INPUTS 100
#define MAX_OUTPUTS 100
#define MAX_NAME_LENGTH 100

typedef struct node {
    char *name;
    int num_inputs;
    int num_outputs;
    int *inputs;
    int *outputs;
    int value;
} node_t;

typedef struct circuit {
    int num_nodes;
    int num_inputs;
    int num_outputs;
    node_t **nodes;
    int *inputs;
    int *outputs;
} circuit_t;

circuit_t *create_circuit(int num_nodes, int num_inputs, int num_outputs) {
    circuit_t *circuit = malloc(sizeof(circuit_t));
    circuit->num_nodes = num_nodes;
    circuit->num_inputs = num_inputs;
    circuit->num_outputs = num_outputs;
    circuit->nodes = malloc(sizeof(node_t *) * num_nodes);
    circuit->inputs = malloc(sizeof(int) * num_inputs);
    circuit->outputs = malloc(sizeof(int) * num_outputs);
    return circuit;
}

void free_circuit(circuit_t *circuit) {
    for (int i = 0; i < circuit->num_nodes; i++) {
        free(circuit->nodes[i]->name);
        free(circuit->nodes[i]->inputs);
        free(circuit->nodes[i]->outputs);
        free(circuit->nodes[i]);
    }
    free(circuit->nodes);
    free(circuit->inputs);
    free(circuit->outputs);
    free(circuit);
}

node_t *create_node(char *name, int num_inputs, int num_outputs) {
    node_t *node = malloc(sizeof(node_t));
    node->name = malloc(sizeof(char) * MAX_NAME_LENGTH);
    strcpy(node->name, name);
    node->num_inputs = num_inputs;
    node->num_outputs = num_outputs;
    node->inputs = malloc(sizeof(int) * num_inputs);
    node->outputs = malloc(sizeof(int) * num_outputs);
    node->value = 0;
    return node;
}

void free_node(node_t *node) {
    free(node->name);
    free(node->inputs);
    free(node->outputs);
    free(node);
}

void add_node(circuit_t *circuit, node_t *node) {
    circuit->nodes[circuit->num_nodes++] = node;
}

void add_input(circuit_t *circuit, int input) {
    circuit->inputs[circuit->num_inputs++] = input;
}

void add_output(circuit_t *circuit, int output) {
    circuit->outputs[circuit->num_outputs++] = output;
}

int get_node_value(circuit_t *circuit, int node) {
    if (node < circuit->num_inputs) {
        return circuit->inputs[node];
    } else {
        node_t *node_ptr = circuit->nodes[node - circuit->num_inputs];
        for (int i = 0; i < node_ptr->num_inputs; i++) {
            node_ptr->value = get_node_value(circuit, node_ptr->inputs[i]);
        }
        return node_ptr->value;
    }
}

void print_circuit(circuit_t *circuit) {
    printf("Circuit:\n");
    printf("  Nodes:\n");
    for (int i = 0; i < circuit->num_nodes; i++) {
        node_t *node = circuit->nodes[i];
        printf("    %s (", node->name);
        for (int j = 0; j < node->num_inputs; j++) {
            printf("%d", node->inputs[j]);
            if (j < node->num_inputs - 1) {
                printf(", ");
            }
        }
        printf(" -> ");
        for (int j = 0; j < node->num_outputs; j++) {
            printf("%d", node->outputs[j]);
            if (j < node->num_outputs - 1) {
                printf(", ");
            }
        }
        printf(")\n");
    }
    printf("  Inputs:\n");
    for (int i = 0; i < circuit->num_inputs; i++) {
        printf("    %d\n", circuit->inputs[i]);
    }
    printf("  Outputs:\n");
    for (int i = 0; i < circuit->num_outputs; i++) {
        printf("    %d\n", circuit->outputs[i]);
    }
}

int main() {
    // Create a circuit with 5 nodes, 3 inputs, and 2 outputs
    circuit_t *circuit = create_circuit(5, 3, 2);

    // Create the nodes
    node_t *node1 = create_node("AND", 2, 1);
    node_t *node2 = create_node("OR", 2, 1);
    node_t *node3 = create_node("XOR", 2, 1);
    node_t *node4 = create_node("NOT", 1, 1);
    node_t *node5 = create_node("OUTPUT", 1, 0);

    // Add the nodes to the circuit
    add_node(circuit, node1);
    add_node(circuit, node2);
    add_node(circuit, node3);
    add_node(circuit, node4);
    add_node(circuit, node5);

    // Add the inputs to the circuit
    add_input(circuit, 0);
    add_input(circuit, 1);
    add_input(circuit, 1);

    // Add the outputs to the circuit
    add_output(circuit, node5->outputs[0]);

    // Connect the nodes
    node1->inputs[0] = circuit->inputs[0];
    node1->inputs[1] = circuit->inputs[1];
    node1->outputs[0] = node5->inputs[0];
    node2->inputs[0] = circuit->inputs[1];
    node2->inputs[1] = circuit->inputs[2];
    node2->outputs[0] = node5->inputs[0];
    node3->inputs[0] = circuit->inputs[0];
    node3->inputs[1] = circuit->inputs[2];
    node3->outputs[0] = node4->inputs[0];
    node4->outputs[0] = node5->inputs[0];

    // Print the circuit
    print_circuit(circuit);

    // Simulate the circuit
    int output = get_node_value(circuit, circuit->outputs[0]);

    // Print the output
    printf("Output: %d\n", output);

    // Free the circuit
    free_circuit(circuit);

    return 0;
}