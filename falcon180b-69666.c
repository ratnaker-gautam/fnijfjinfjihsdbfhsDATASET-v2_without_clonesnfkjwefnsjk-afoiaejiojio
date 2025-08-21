//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 100

typedef struct {
    int node1;
    int node2;
    int weight;
} Edge;

typedef struct {
    int num_edges;
    Edge edges[MAX_EDGES];
} Node;

Node nodes[MAX_NODES];

void add_node(int node_id) {
    Node* new_node = &nodes[node_id];
    new_node->num_edges = 0;
}

void add_edge(int node1_id, int node2_id, int weight) {
    Node* node1 = &nodes[node1_id];
    Node* node2 = &nodes[node2_id];

    Edge* new_edge = &node1->edges[node1->num_edges];
    new_edge->node1 = node1_id;
    new_edge->node2 = node2_id;
    new_edge->weight = weight;

    node1->num_edges++;
    node2->num_edges++;
}

void print_node(int node_id) {
    Node* node = &nodes[node_id];

    printf("Node %d:\n", node_id);
    printf("Edges:\n");

    for (int i = 0; i < node->num_edges; i++) {
        Edge* edge = &node->edges[i];
        printf("Node %d - Node %d, Weight: %d\n", edge->node1, edge->node2, edge->weight);
    }
}

void print_graph() {
    for (int i = 0; i < MAX_NODES; i++) {
        print_node(i);
    }
}

int main() {
    add_node(0);
    add_node(1);
    add_node(2);

    add_edge(0, 1, 5);
    add_edge(1, 2, 2);

    print_graph();

    return 0;
}