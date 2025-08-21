//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 1000
#define MAX_NODES 10000
#define MAX_EDGES 20000

typedef struct {
    int type;
    int value;
    int index;
} Component;

typedef struct {
    int index;
    int value;
} Node;

typedef struct {
    int index;
    double value;
} Edge;

Component components[MAX_COMPONENTS];
Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_components = 0;
int num_nodes = 0;
int num_edges = 0;

void add_component(int type, int value) {
    if (num_components >= MAX_COMPONENTS) {
        printf("Error: Max components reached.\n");
        return;
    }
    components[num_components].type = type;
    components[num_components].value = value;
    components[num_components].index = num_components;
    num_components++;
}

void add_node(int value) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Max nodes reached.\n");
        return;
    }
    nodes[num_nodes].index = num_nodes;
    nodes[num_nodes].value = value;
    num_nodes++;
}

void add_edge(int node1, int node2, double value) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Max edges reached.\n");
        return;
    }
    edges[num_edges].index = num_edges;
    edges[num_edges].value = value;
    num_edges++;
}

int main() {
    add_component(1, 10);
    add_component(2, 20);
    add_component(3, 30);
    add_node(0);
    add_node(1);
    add_node(2);
    add_edge(0, 1, 1);
    add_edge(1, 2, 2);
    add_edge(0, 2, 3);
    return 0;
}