//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int node1;
    int node2;
    int weight;
} Edge;

Edge edges[MAX_EDGES];
int num_edges;

int nodes[MAX_NODES];
int num_nodes;

void add_node(int node) {
    nodes[num_nodes++] = node;
}

void add_edge(int node1, int node2, int weight) {
    Edge edge = {node1, node2, weight};
    edges[num_edges++] = edge;
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: (%d, %d, %d)\n", i, edges[i].node1, edges[i].node2, edges[i].weight);
    }
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%d ", nodes[i]);
    }
    printf("\n");
}

int main() {
    add_node(1);
    add_node(2);
    add_node(3);
    add_node(4);
    add_edge(1, 2, 5);
    add_edge(2, 3, 3);
    add_edge(3, 4, 4);
    add_edge(4, 1, 2);
    print_nodes();
    print_edges();
    return 0;
}