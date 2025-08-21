//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int node1;
    int node2;
    int weight;
} Edge;

typedef struct {
    int id;
    char name[20];
} Node;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int num_nodes = 0;
int num_edges = 0;

void add_node(char *name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes + 1;
    num_nodes++;
}

void add_edge(int node1, int node2, int weight) {
    edges[num_edges].node1 = node1;
    edges[num_edges].node2 = node2;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s\n", i + 1, nodes[i].name);
    }
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: %d - %d (%d)\n", i + 1, edges[i].node1, edges[i].node2, edges[i].weight);
    }
}

int main() {
    add_node("Alice");
    add_node("Bob");
    add_node("Charlie");
    add_node("Dave");
    add_edge(1, 2, 10);
    add_edge(2, 3, 5);
    add_edge(3, 4, 2);
    add_edge(1, 4, 8);
    print_nodes();
    print_edges();
    return 0;
}