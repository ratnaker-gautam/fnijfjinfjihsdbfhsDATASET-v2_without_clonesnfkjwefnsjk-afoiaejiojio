//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 1000
#define MAX_LABEL_LENGTH 20

typedef struct {
    int id;
    char label[MAX_LABEL_LENGTH];
} Node;

typedef struct {
    int src;
    int dest;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes, num_edges;

void add_node(int id, char *label) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].label, label);
    num_nodes++;
}

void add_edge(int src, int dest, int weight) {
    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_nodes() {
    int i;
    for (i = 0; i < num_nodes; i++) {
        printf("%d - %s\n", nodes[i].id, nodes[i].label);
    }
}

void print_edges() {
    int i;
    for (i = 0; i < num_edges; i++) {
        printf("%d -> %d (%d)\n", edges[i].src, edges[i].dest, edges[i].weight);
    }
}

int main() {
    int i;

    // Add nodes
    add_node(1, "Node A");
    add_node(2, "Node B");
    add_node(3, "Node C");
    add_node(4, "Node D");

    // Add edges
    add_edge(1, 2, 10);
    add_edge(2, 3, 5);
    add_edge(3, 4, 15);

    // Print nodes and edges
    printf("Nodes:\n");
    print_nodes();
    printf("\nEdges:\n");
    print_edges();

    return 0;
}