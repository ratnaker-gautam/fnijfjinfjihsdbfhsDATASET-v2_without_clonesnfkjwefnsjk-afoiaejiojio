//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    char name[10];
    int num_edges;
    struct Edge *edges[MAX_EDGES];
} Node;

typedef struct {
    Node *node1;
    Node *node2;
    int weight;
} Edge;

Node *nodes[MAX_NODES];
int num_nodes = 0;

void add_node(char *name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        return;
    }
    Node *node = (Node *) malloc(sizeof(Node));
    strncpy(node->name, name, strlen(name));
    node->id = num_nodes++;
    node->num_edges = 0;
    nodes[node->id] = node;
}

void add_edge(int node1_id, int node2_id, int weight) {
    Node *node1 = nodes[node1_id];
    Node *node2 = nodes[node2_id];
    Edge *edge = (Edge *) malloc(sizeof(Edge));
    edge->node1 = node1;
    edge->node2 = node2;
    edge->weight = weight;
    node1->edges[node1->num_edges++] = edge;
    node2->edges[node2->num_edges++] = edge;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%d: %s\n", i, nodes[i]->name);
    }
}

void print_edges(Node *node) {
    for (int i = 0; i < node->num_edges; i++) {
        Edge *edge = node->edges[i];
        printf("%d -- %d (%d)\n", edge->node1->id, edge->node2->id, edge->weight);
    }
}

void print_graph() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d:\n", i);
        print_edges(nodes[i]);
    }
}

int main() {
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_edge(0, 1, 10);
    add_edge(0, 2, 5);
    add_edge(1, 2, 15);
    add_edge(1, 3, 20);
    print_graph();
    return 0;
}