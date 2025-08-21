//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    char name[20];
    int neighbors[MAX_NODES];
    int num_neighbors;
} node_t;

typedef struct {
    int from;
    int to;
    int weight;
} edge_t;

node_t nodes[MAX_NODES];
edge_t edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(int id, char* name) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].num_neighbors = 0;
    num_nodes++;
}

void add_edge(int from, int to, int weight) {
    edges[num_edges].from = from;
    edges[num_edges].to = to;
    edges[num_edges].weight = weight;
    nodes[from].neighbors[nodes[from].num_neighbors++] = to;
    num_edges++;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%d: %s (neighbors: ", nodes[i].id, nodes[i].name);
        for (int j = 0; j < nodes[i].num_neighbors; j++) {
            printf("%d ", nodes[i].neighbors[j]);
        }
        printf(")\n");
    }
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d (weight: %d)\n", edges[i].from, edges[i].to, edges[i].weight);
    }
}

int main() {
    add_node(1, "node1");
    add_node(2, "node2");
    add_node(3, "node3");
    add_edge(1, 2, 10);
    add_edge(2, 3, 20);
    add_edge(3, 1, 30);
    print_nodes();
    print_edges();
    return 0;
}