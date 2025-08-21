//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_WEIGHT 1000

typedef struct {
    int id;
    char name[20];
} Node;

typedef struct {
    int id;
    int weight;
    Node* from;
    Node* to;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(Node* node) {
    nodes[num_nodes++] = *node;
}

void add_edge(Edge* edge) {
    edges[num_edges++] = *edge;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d. %s\n", nodes[i].id, nodes[i].name);
    }
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%d. From %d to %d with weight %d\n", i+1, edges[i].from->id, edges[i].to->id, edges[i].weight);
    }
}

int main() {
    // Add nodes
    Node node1 = {1, "Node 1"};
    Node node2 = {2, "Node 2"};
    Node node3 = {3, "Node 3"};
    Node node4 = {4, "Node 4"};
    add_node(&node1);
    add_node(&node2);
    add_node(&node3);
    add_node(&node4);

    // Add edges
    Edge edge1 = {1, 10, &node1, &node2};
    Edge edge2 = {2, 5, &node2, &node3};
    Edge edge3 = {3, 15, &node3, &node4};
    add_edge(&edge1);
    add_edge(&edge2);
    add_edge(&edge3);

    // Print nodes and edges
    print_nodes();
    print_edges();

    return 0;
}