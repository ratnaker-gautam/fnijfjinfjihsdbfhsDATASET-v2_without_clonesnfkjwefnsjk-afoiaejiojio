//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_LABEL_LENGTH 20

typedef struct {
    int id;
    char label[MAX_LABEL_LENGTH];
} Node;

typedef struct {
    int src, dest;
    char label[MAX_LABEL_LENGTH];
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes, num_edges;

void add_node(int id, char* label) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        return;
    }

    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].label, label);
    num_nodes++;
}

void add_edge(int src, int dest, char* label) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges reached.\n");
        return;
    }

    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    strcpy(edges[num_edges].label, label);
    num_edges++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d - %s\n", nodes[i].id, nodes[i].label);
    }
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d - %s\n", edges[i].src, edges[i].dest, edges[i].label);
    }
}

int main() {
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");

    add_edge(1, 2, "Edge 1");
    add_edge(2, 3, "Edge 2");

    print_nodes();
    print_edges();

    return 0;
}