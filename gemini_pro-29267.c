//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_INPUTS 10
#define MAX_OUTPUTS 10
#define MAX_GATES 10

typedef enum {
    NODE_TYPE_INPUT,
    NODE_TYPE_OUTPUT,
    NODE_TYPE_AND,
    NODE_TYPE_OR,
    NODE_TYPE_NOT,
    NODE_TYPE_XOR
} node_type_t;

typedef struct {
    node_type_t type;
    int num_inputs;
    int inputs[MAX_INPUTS];
    int output;
} node_t;

typedef struct {
    int num_nodes;
    node_t nodes[MAX_NODES];
} circuit_t;

circuit_t circuit;

void init_circuit() {
    circuit.num_nodes = 0;
}

void add_input_node(int output) {
    node_t node;
    node.type = NODE_TYPE_INPUT;
    node.num_inputs = 0;
    node.output = output;
    circuit.nodes[circuit.num_nodes++] = node;
}

void add_output_node(int input) {
    node_t node;
    node.type = NODE_TYPE_OUTPUT;
    node.num_inputs = 1;
    node.inputs[0] = input;
    node.output = -1;
    circuit.nodes[circuit.num_nodes++] = node;
}

void add_and_node(int output, int input1, int input2) {
    node_t node;
    node.type = NODE_TYPE_AND;
    node.num_inputs = 2;
    node.inputs[0] = input1;
    node.inputs[1] = input2;
    node.output = output;
    circuit.nodes[circuit.num_nodes++] = node;
}

void add_or_node(int output, int input1, int input2) {
    node_t node;
    node.type = NODE_TYPE_OR;
    node.num_inputs = 2;
    node.inputs[0] = input1;
    node.inputs[1] = input2;
    node.output = output;
    circuit.nodes[circuit.num_nodes++] = node;
}

void add_not_node(int output, int input) {
    node_t node;
    node.type = NODE_TYPE_NOT;
    node.num_inputs = 1;
    node.inputs[0] = input;
    node.output = output;
    circuit.nodes[circuit.num_nodes++] = node;
}

void add_xor_node(int output, int input1, int input2) {
    node_t node;
    node.type = NODE_TYPE_XOR;
    node.num_inputs = 2;
    node.inputs[0] = input1;
    node.inputs[1] = input2;
    node.output = output;
    circuit.nodes[circuit.num_nodes++] = node;
}

void evaluate_circuit() {
    for (int i = 0; i < circuit.num_nodes; i++) {
        node_t node = circuit.nodes[i];
        switch (node.type) {
            case NODE_TYPE_INPUT:
                break;
            case NODE_TYPE_OUTPUT:
                break;
            case NODE_TYPE_AND:
                node.output = node.inputs[0] && node.inputs[1];
                break;
            case NODE_TYPE_OR:
                node.output = node.inputs[0] || node.inputs[1];
                break;
            case NODE_TYPE_NOT:
                node.output = !node.inputs[0];
                break;
            case NODE_TYPE_XOR:
                node.output = node.inputs[0] != node.inputs[1];
                break;
        }
    }
}

void print_circuit() {
    for (int i = 0; i < circuit.num_nodes; i++) {
        node_t node = circuit.nodes[i];
        printf("Node %d: ", i);
        switch (node.type) {
            case NODE_TYPE_INPUT:
                printf("Input\n");
                break;
            case NODE_TYPE_OUTPUT:
                printf("Output\n");
                break;
            case NODE_TYPE_AND:
                printf("AND %d %d\n", node.inputs[0], node.inputs[1]);
                break;
            case NODE_TYPE_OR:
                printf("OR %d %d\n", node.inputs[0], node.inputs[1]);
                break;
            case NODE_TYPE_NOT:
                printf("NOT %d\n", node.inputs[0]);
                break;
            case NODE_TYPE_XOR:
                printf("XOR %d %d\n", node.inputs[0], node.inputs[1]);
                break;
        }
    }
}

int main() {
    init_circuit();

    // Add input nodes
    add_input_node(0);
    add_input_node(1);

    // Add output nodes
    add_output_node(2);
    add_output_node(3);

    // Add gates
    add_and_node(4, 0, 1);
    add_or_node(5, 0, 1);
    add_not_node(6, 0);
    add_xor_node(7, 0, 1);

    // Evaluate the circuit
    evaluate_circuit();

    // Print the circuit
    print_circuit();

    return 0;
}