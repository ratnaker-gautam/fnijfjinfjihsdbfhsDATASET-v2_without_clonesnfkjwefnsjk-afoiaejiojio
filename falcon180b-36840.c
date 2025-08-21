//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000

typedef struct {
    int id;
    char name[50];
} Node;

typedef struct {
    int id;
    int from;
    int to;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char *name) {
    Node *new_node = &nodes[num_nodes++];
    strcpy(new_node->name, name);
    new_node->id = num_nodes - 1;
}

void add_edge(int from, int to) {
    Edge *new_edge = &edges[num_edges++];
    new_edge->id = num_edges - 1;
    new_edge->from = from;
    new_edge->to = to;
}

void print_node(Node *node) {
    printf("Node %d: %s\n", node->id, node->name);
}

void print_edge(Edge *edge) {
    printf("Edge %d: (%d, %d)\n", edge->id, edge->from, edge->to);
}

int main() {
    add_node("Ada Lovelace");
    add_node("Charles Babbage");
    add_node("Alan Turing");
    add_edge(0, 1);
    add_edge(1, 2);

    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        print_node(&nodes[i]);
    }

    printf("\nEdges:\n");
    for (int i = 0; i < num_edges; i++) {
        print_edge(&edges[i]);
    }

    return 0;
}