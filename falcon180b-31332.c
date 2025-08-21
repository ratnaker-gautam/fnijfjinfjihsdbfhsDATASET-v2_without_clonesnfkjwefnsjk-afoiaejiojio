//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    char *name;
    double x;
    double y;
} Node;

typedef struct {
    int src;
    int dest;
    double weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int num_nodes = 0;
int num_edges = 0;

void add_node(int id, char *name, double x, double y) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes exceeded.\n");
        exit(1);
    }
    nodes[num_nodes].id = id;
    nodes[num_nodes].name = name;
    nodes[num_nodes].x = x;
    nodes[num_nodes].y = y;
    num_nodes++;
}

void add_edge(int src, int dest, double weight) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges exceeded.\n");
        exit(1);
    }
    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d %s (%f, %f)\n", nodes[i].id, nodes[i].name, nodes[i].x, nodes[i].y);
    }
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d (%f)\n", edges[i].src, edges[i].dest, edges[i].weight);
    }
}

int main() {
    // Add nodes
    add_node(1, "Node 1", 0, 0);
    add_node(2, "Node 2", 1, 0);
    add_node(3, "Node 3", 0, 1);
    add_node(4, "Node 4", 1, 1);

    // Add edges
    add_edge(1, 2, 1.0);
    add_edge(1, 3, 1.0);
    add_edge(2, 3, 1.0);
    add_edge(2, 4, 1.0);

    // Print nodes and edges
    print_nodes();
    print_edges();

    return 0;
}