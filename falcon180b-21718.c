//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_WEIGHT 1000

typedef struct {
    int id;
    char name[20];
} node_t;

typedef struct {
    int src;
    int dest;
    int weight;
} edge_t;

int num_nodes = 0;
node_t nodes[MAX_NODES];
int num_edges = 0;
edge_t edges[MAX_EDGES];

void add_node(int id, char* name) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    num_nodes++;
}

void add_edge(int src, int dest, int weight) {
    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_node(node_t node) {
    printf("Node ID: %d, Name: %s\n", node.id, node.name);
}

void print_edge(edge_t edge) {
    printf("Edge from Node %d to Node %d with weight %d\n", edge.src, edge.dest, edge.weight);
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        print_node(nodes[i]);
    }
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        print_edge(edges[i]);
    }
}

int main() {
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_edge(1, 2, 10);
    add_edge(2, 3, 20);
    add_edge(3, 1, 30);

    print_nodes();
    print_edges();

    return 0;
}