//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000

typedef struct {
    int value;
    int type; // 0 for input, 1 for output
} Node;

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int num_nodes = 0;
int num_edges = 0;

void add_node(int value, int type) {
    nodes[num_nodes].value = value;
    nodes[num_nodes].type = type;
    num_nodes++;
}

void add_edge(int from, int to, int weight) {
    edges[num_edges].from = from;
    edges[num_edges].to = to;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d (%s)\n", nodes[i].value, nodes[i].type == 0? "input" : "output");
    }
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d (%d)\n", edges[i].from, edges[i].to, edges[i].weight);
    }
}

int main() {
    // Example circuit:
    // (input) -> (gate) -> (output)
    add_node(0, 0);
    add_node(1, 1);
    add_edge(0, 1, 1);

    print_nodes();
    print_edges();

    return 0;
}