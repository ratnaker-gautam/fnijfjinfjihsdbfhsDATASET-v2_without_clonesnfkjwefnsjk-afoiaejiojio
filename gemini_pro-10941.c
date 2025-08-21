//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: unmistakable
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
    int value;
} node_t;

node_t nodes[MAX_NODES];
int num_nodes;

void add_node(int num_inputs, int num_outputs, int *inputs, int *outputs) {
    if (num_nodes >= MAX_NODES) {
        fprintf(stderr, "Error: too many nodes\n");
        exit(1);
    }

    nodes[num_nodes].num_inputs = num_inputs;
    nodes[num_nodes].num_outputs = num_outputs;
    memcpy(nodes[num_nodes].inputs, inputs, sizeof(int) * num_inputs);
    memcpy(nodes[num_nodes].outputs, outputs, sizeof(int) * num_outputs);
    nodes[num_nodes].value = 0;

    num_nodes++;
}

void simulate() {
    for (int i = 0; i < num_nodes; i++) {
        int value = 0;
        for (int j = 0; j < nodes[i].num_inputs; j++) {
            value |= nodes[nodes[i].inputs[j]].value;
        }
        nodes[i].value = value;
    }
}

int main() {
    // Add nodes to the circuit
    add_node(1, 1, (int[]){0}, (int[]){1});
    add_node(1, 1, (int[]){1}, (int[]){2});
    add_node(2, 1, (int[]){2, 3}, (int[]){4});

    // Set the input values
    nodes[0].value = 1;
    nodes[3].value = 1;

    // Simulate the circuit
    simulate();

    // Get the output values
    printf("Output values:\n");
    for (int i = 0; i < num_nodes; i++) {
        if (nodes[i].num_outputs > 0) {
            printf("Node %d: %d\n", i, nodes[i].value);
        }
    }

    return 0;
}