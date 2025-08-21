//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
    int id;
    char name[32];
    int type; // 0=input, 1=output, 2=and, 3=or, 4=not
    int num_inputs;
    int inputs[MAX_EDGES];
    int output;
} node;

typedef struct {
    int id;
    node *n1;
    node *n2;
} edge;

node nodes[MAX_NODES];
edge edges[MAX_EDGES];
int num_nodes;
int num_edges;

void add_node(int id, char *name, int type, int num_inputs, int *inputs, int output) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].type = type;
    nodes[num_nodes].num_inputs = num_inputs;
    for (int i = 0; i < num_inputs; i++) {
        nodes[num_nodes].inputs[i] = inputs[i];
    }
    nodes[num_nodes].output = output;
    num_nodes++;
}

void add_edge(int id, node *n1, node *n2) {
    edges[num_edges].id = id;
    edges[num_edges].n1 = n1;
    edges[num_edges].n2 = n2;
    num_edges++;
}

void print_circuit() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s (%d)\n", nodes[i].id, nodes[i].name, nodes[i].type);
        if (nodes[i].type != 0) {
            for (int j = 0; j < nodes[i].num_inputs; j++) {
                printf("  Input %d: %d\n", j, nodes[i].inputs[j]);
            }
            printf("  Output: %d\n", nodes[i].output);
        }
    }

    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: %s -> %s\n", edges[i].id, edges[i].n1->name, edges[i].n2->name);
    }
}

int main() {
    // Create the nodes
    add_node(0, "input1", 0, 0, NULL, -1);
    add_node(1, "input2", 0, 0, NULL, -1);
    add_node(2, "and1", 2, 2, (int[]){0, 1}, -1);
    add_node(3, "not1", 4, 1, (int[]){2}, -1);
    add_node(4, "output1", 1, 1, (int[]){3}, -1);

    // Create the edges
    add_edge(0, nodes+0, nodes+2);
    add_edge(1, nodes+1, nodes+2);
    add_edge(2, nodes+2, nodes+3);
    add_edge(3, nodes+3, nodes+4);

    // Print the circuit
    print_circuit();

    return 0;
}