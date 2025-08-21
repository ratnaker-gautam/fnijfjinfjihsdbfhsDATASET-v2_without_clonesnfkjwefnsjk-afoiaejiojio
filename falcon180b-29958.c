//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct node {
    int id;
    char name[20];
    int degree;
    struct node *neighbors[MAX_EDGES];
} node_t;

typedef struct edge {
    node_t *node1;
    node_t *node2;
    int weight;
} edge_t;

void add_edge(node_t *node1, node_t *node2, int weight) {
    edge_t *edge = malloc(sizeof(edge_t));
    edge->node1 = node1;
    edge->node2 = node2;
    edge->weight = weight;
    node1->neighbors[node1->degree++] = edge->node2;
    node2->neighbors[node2->degree++] = edge->node1;
}

void print_node(node_t *node) {
    printf("ID: %d, Name: %s, Degree: %d\n", node->id, node->name, node->degree);
}

void print_edge(edge_t *edge) {
    printf("ID1: %d, ID2: %d, Weight: %d\n", edge->node1->id, edge->node2->id, edge->weight);
}

void print_graph(node_t *nodes, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        print_node(nodes + i);
    }
}

int main() {
    node_t nodes[MAX_NODES];
    int num_nodes = 0;

    // Add nodes
    node_t *node1 = malloc(sizeof(node_t));
    strcpy(node1->name, "Node 1");
    node1->id = 1;
    nodes[num_nodes++] = *node1;

    node_t *node2 = malloc(sizeof(node_t));
    strcpy(node2->name, "Node 2");
    node2->id = 2;
    nodes[num_nodes++] = *node2;

    node_t *node3 = malloc(sizeof(node_t));
    strcpy(node3->name, "Node 3");
    node3->id = 3;
    nodes[num_nodes++] = *node3;

    // Add edges
    add_edge(nodes + 0, nodes + 1, 5);
    add_edge(nodes + 0, nodes + 2, 10);
    add_edge(nodes + 1, nodes + 2, 15);

    // Print graph
    print_graph(nodes, num_nodes);

    return 0;
}