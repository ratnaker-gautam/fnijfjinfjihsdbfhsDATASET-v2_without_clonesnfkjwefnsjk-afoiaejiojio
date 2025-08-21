//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct node {
    char name[20];
    int neighbors[MAX_EDGES];
    int num_neighbors;
} Node;

typedef struct edge {
    Node* node1;
    Node* node2;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char* name) {
    Node* new_node = &nodes[num_nodes++];
    strcpy(new_node->name, name);
    new_node->num_neighbors = 0;
}

void add_edge(char* node1_name, char* node2_name, int weight) {
    Node* node1 = NULL;
    Node* node2 = NULL;

    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, node1_name) == 0) {
            node1 = &nodes[i];
        } else if (strcmp(nodes[i].name, node2_name) == 0) {
            node2 = &nodes[i];
        }
    }

    Edge* new_edge = &edges[num_edges++];
    new_edge->node1 = node1;
    new_edge->node2 = node2;
    new_edge->weight = weight;

    node1->neighbors[node1->num_neighbors++] = num_edges - 1;
    node2->neighbors[node2->num_neighbors++] = num_edges - 1;
}

void print_graph() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s\n", i, nodes[i].name);
        printf("Neighbors: ");
        for (int j = 0; j < nodes[i].num_neighbors; j++) {
            printf("%d ", nodes[i].neighbors[j]);
        }
        printf("\n");
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");
    add_node("Node 5");

    add_edge("Node 1", "Node 2", 10);
    add_edge("Node 2", "Node 3", 20);
    add_edge("Node 3", "Node 4", 30);
    add_edge("Node 4", "Node 5", 40);
    add_edge("Node 5", "Node 1", 50);

    print_graph();

    return 0;
}