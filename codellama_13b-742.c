//Code Llama-13B DATASET v1.0 Category: Classical Circuit Simulator ; Style: happy
// Happy Circuit Simulator

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_CIRCUITS 100

typedef struct {
    char name[10];
    int input_count;
    int output_count;
    int *inputs;
    int *outputs;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int node_count;
} Circuit;

void init_circuit(Circuit *circuit) {
    circuit->node_count = 0;
    memset(circuit->nodes, 0, sizeof(Node) * MAX_NODES);
}

void add_node(Circuit *circuit, char *name, int input_count, int output_count) {
    Node *node = &circuit->nodes[circuit->node_count];
    strcpy(node->name, name);
    node->input_count = input_count;
    node->output_count = output_count;
    node->inputs = malloc(sizeof(int) * input_count);
    node->outputs = malloc(sizeof(int) * output_count);
    circuit->node_count++;
}

void add_input(Circuit *circuit, char *name) {
    Node *node = &circuit->nodes[circuit->node_count - 1];
    strcpy(node->inputs[node->input_count], name);
    node->input_count++;
}

void add_output(Circuit *circuit, char *name) {
    Node *node = &circuit->nodes[circuit->node_count - 1];
    strcpy(node->outputs[node->output_count], name);
    node->output_count++;
}

void simulate(Circuit *circuit) {
    for (int i = 0; i < circuit->node_count; i++) {
        Node *node = &circuit->nodes[i];
        for (int j = 0; j < node->input_count; j++) {
            int input = node->inputs[j];
            for (int k = 0; k < circuit->node_count; k++) {
                Node *other_node = &circuit->nodes[k];
                if (other_node->output_count > 0 && other_node->outputs[0] == input) {
                    simulate(other_node);
                }
            }
        }
    }
}

int main() {
    Circuit circuit;
    init_circuit(&circuit);

    add_node(&circuit, "And", 2, 1);
    add_input(&circuit, "A");
    add_input(&circuit, "B");
    add_output(&circuit, "C");

    add_node(&circuit, "Or", 2, 1);
    add_input(&circuit, "A");
    add_input(&circuit, "B");
    add_output(&circuit, "C");

    simulate(&circuit);

    return 0;
}