//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_INPUTS 10
#define MAX_OUTPUTS 10

typedef struct {
    int num_inputs;
    int num_outputs;
    int inputs[MAX_INPUTS];
    int outputs[MAX_OUTPUTS];
} Node;

Node nodes[MAX_NODES];
int num_nodes = 0;

void add_node(int num_inputs, int num_outputs) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: too many nodes\n");
        exit(1);
    }

    Node node;
    node.num_inputs = num_inputs;
    node.num_outputs = num_outputs;

    for (int i = 0; i < num_inputs; i++) {
        node.inputs[i] = -1;
    }

    for (int i = 0; i < num_outputs; i++) {
        node.outputs[i] = -1;
    }

    nodes[num_nodes] = node;
    num_nodes++;
}

void connect_nodes(int node1, int output1, int node2, int input2) {
    if (node1 < 0 || node1 >= num_nodes) {
        printf("Error: invalid node1\n");
        exit(1);
    }

    if (output1 < 0 || output1 >= nodes[node1].num_outputs) {
        printf("Error: invalid output1\n");
        exit(1);
    }

    if (node2 < 0 || node2 >= num_nodes) {
        printf("Error: invalid node2\n");
        exit(1);
    }

    if (input2 < 0 || input2 >= nodes[node2].num_inputs) {
        printf("Error: invalid input2\n");
        exit(1);
    }

    nodes[node1].outputs[output1] = node2;
    nodes[node2].inputs[input2] = node1;
}

void set_input(int node, int input, int value) {
    if (node < 0 || node >= num_nodes) {
        printf("Error: invalid node\n");
        exit(1);
    }

    if (input < 0 || input >= nodes[node].num_inputs) {
        printf("Error: invalid input\n");
        exit(1);
    }

    nodes[node].inputs[input] = value;
}

int get_output(int node, int output) {
    if (node < 0 || node >= num_nodes) {
        printf("Error: invalid node\n");
        exit(1);
    }

    if (output < 0 || output >= nodes[node].num_outputs) {
        printf("Error: invalid output\n");
        exit(1);
    }

    return nodes[node].outputs[output];
}

void print_circuit() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d:\n", i);
        printf("  Inputs:");
        for (int j = 0; j < nodes[i].num_inputs; j++) {
            printf(" %d", nodes[i].inputs[j]);
        }
        printf("\n");
        printf("  Outputs:");
        for (int j = 0; j < nodes[i].num_outputs; j++) {
            printf(" %d", nodes[i].outputs[j]);
        }
        printf("\n");
    }
}

int main() {
    add_node(2, 2);
    add_node(1, 1);
    add_node(1, 1);

    connect_nodes(0, 0, 1, 0);
    connect_nodes(0, 1, 2, 0);

    set_input(0, 0, 1);
    set_input(0, 1, 0);

    int output = get_output(2, 0);

    printf("Output: %d\n", output);

    return 0;
}