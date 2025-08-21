//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct node {
    char name[20];
    int id;
} Node;

typedef struct edge {
    int source;
    int destination;
} Edge;

int num_nodes = 0;
int num_edges = 0;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

void add_node(char *name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

void add_edge(int source, int destination) {
    edges[num_edges].source = source;
    edges[num_edges].destination = destination;
    num_edges++;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%d. %s\n", i+1, nodes[i].name);
    }
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: %d -> %d\n", i+1, edges[i].source, edges[i].destination);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");

    add_edge(0, 1);
    add_edge(1, 2);
    add_edge(2, 0);

    print_nodes();
    print_edges();

    return 0;
}