//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int id;
    int connected;
} Node;

typedef struct {
    int source;
    int destination;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int num_nodes = 0;
int num_edges = 0;

void add_node(char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes exceeded.\n");
        exit(1);
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].connected = 0;
    num_nodes++;
}

void add_edge(int source, int destination, int weight) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges exceeded.\n");
        exit(1);
    }
    edges[num_edges].source = source;
    edges[num_edges].destination = destination;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_graph() {
    printf("Graph:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s\n", i, nodes[i].name);
    }
    printf("\nEdges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: %d -> %d (weight = %d)\n", i, edges[i].source, edges[i].destination, edges[i].weight);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");
    add_node("Node 5");
    add_edge(0, 1, 5);
    add_edge(0, 2, 10);
    add_edge(1, 2, 5);
    add_edge(2, 3, 10);
    add_edge(3, 4, 5);
    add_edge(4, 1, 10);
    print_graph();
    return 0;
}