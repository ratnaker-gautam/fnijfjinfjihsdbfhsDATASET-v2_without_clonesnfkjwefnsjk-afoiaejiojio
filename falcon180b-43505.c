//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_NODES 1000
#define MAX_EDGES 1000

typedef struct {
    int id;
    char name[32];
} node_t;

typedef struct {
    int src;
    int dest;
    int weight;
} edge_t;

node_t nodes[MAX_NODES];
edge_t edges[MAX_EDGES];

int num_nodes = 0;
int num_edges = 0;

void init_node(int id, const char* name) {
    nodes[id].id = id;
    strncpy(nodes[id].name, name, 31);
    num_nodes++;
}

void init_edge(int src, int dest, int weight) {
    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_node(int id) {
    printf("Node %d: %s\n", id, nodes[id].name);
}

void print_edge(int id) {
    printf("Edge %d: %d -> %d, weight: %d\n", id, edges[id].src, edges[id].dest, edges[id].weight);
}

int main() {
    // Initialize nodes
    init_node(0, "A");
    init_node(1, "B");
    init_node(2, "C");
    init_node(3, "D");
    init_node(4, "E");

    // Initialize edges
    init_edge(0, 1, 5);
    init_edge(1, 2, 3);
    init_edge(2, 3, 2);
    init_edge(3, 4, 1);

    printf("Number of nodes: %d\n", num_nodes);
    printf("Number of edges: %d\n", num_edges);

    // Print all nodes
    for (int i = 0; i < num_nodes; i++) {
        print_node(i);
    }

    // Print all edges
    for (int i = 0; i < num_edges; i++) {
        print_edge(i);
    }

    return 0;
}