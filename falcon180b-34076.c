//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 100

typedef struct {
    char name[10];
    int id;
} Node;

typedef struct {
    int src;
    int dest;
    bool directed;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

void add_edge(int src, int dest, bool directed) {
    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    edges[num_edges].directed = directed;
    num_edges++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d. %s\n", i, nodes[i].name);
    }
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d (%s)\n", edges[i].src, edges[i].dest, edges[i].directed? "directed" : "undirected");
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");
    add_node("Node 5");

    add_edge(0, 1, true);
    add_edge(1, 2, false);
    add_edge(2, 3, true);
    add_edge(3, 4, false);
    add_edge(4, 0, false);

    print_nodes();
    print_edges();

    return 0;
}