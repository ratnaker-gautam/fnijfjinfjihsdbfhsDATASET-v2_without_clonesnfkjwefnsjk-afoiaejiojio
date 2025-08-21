//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_WEIGHT 100

typedef struct Node {
    int id;
    char name[20];
} Node;

typedef struct Edge {
    int weight;
    Node from;
    Node to;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        return;
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

void add_edge(int weight, int from_id, int to_id) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges reached.\n");
        return;
    }
    edges[num_edges].weight = weight;
    edges[num_edges].from = nodes[from_id];
    edges[num_edges].to = nodes[to_id];
    num_edges++;
}

void print_graph() {
    printf("\nGraph:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%s (%d)\n", nodes[i].name, nodes[i].id);
    }
    printf("\nEdges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%s -> %s (%d)\n", nodes[edges[i].from.id].name, nodes[edges[i].to.id].name, edges[i].weight);
    }
}

int main() {
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_edge(1, 0, 1);
    add_edge(2, 1, 2);
    add_edge(3, 2, 3);
    add_edge(4, 3, 0);
    print_graph();
    return 0;
}