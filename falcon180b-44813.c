//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_NAME_LEN 20

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int in_degree;
    int out_degree;
    bool visited;
} Node;

typedef struct {
    int src;
    int dest;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes;
int num_edges;

void init() {
    num_nodes = 0;
    num_edges = 0;
}

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].in_degree = 0;
    nodes[num_nodes].out_degree = 0;
    nodes[num_nodes].visited = false;
    num_nodes++;
}

void add_edge(int src, int dest, int weight) {
    Edge edge = {src, dest, weight};
    edges[num_edges] = edge;
    num_edges++;
    nodes[src].out_degree++;
    nodes[dest].in_degree++;
}

void print_node(int id) {
    printf("%d: %s\n", id, nodes[id].name);
}

void print_graph() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%d: %s (in: %d, out: %d)\n", i, nodes[i].name, nodes[i].in_degree, nodes[i].out_degree);
    }
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d (%d)\n", edges[i].src, edges[i].dest, edges[i].weight);
    }
}

int main() {
    init();

    // add nodes
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_node("E");

    // add edges
    add_edge(0, 1, 5);
    add_edge(0, 2, 2);
    add_edge(1, 2, 1);
    add_edge(2, 0, 3);
    add_edge(2, 3, 4);
    add_edge(3, 4, 2);

    print_graph();

    return 0;
}