//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    char name[20];
} Node;

typedef struct {
    int src;
    int dest;
    int weight;
} Edge;

int num_nodes = 0;
int num_edges = 0;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

void add_node(int id, char* name) {
    nodes[num_nodes] = (Node) {.id = id,.name = name};
    num_nodes++;
}

void add_edge(int src, int dest, int weight) {
    edges[num_edges] = (Edge) {.src = src,.dest = dest,.weight = weight};
    num_edges++;
}

void print_graph() {
    printf("Graph:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s\n", nodes[i].id, nodes[i].name);
    }
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: (%d, %d) with weight %d\n", i, edges[i].src, edges[i].dest, edges[i].weight);
    }
}

int main() {
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_node(4, "Node 4");
    add_node(5, "Node 5");

    add_edge(1, 2, 5);
    add_edge(2, 3, 3);
    add_edge(3, 4, 2);
    add_edge(4, 5, 1);

    print_graph();

    return 0;
}