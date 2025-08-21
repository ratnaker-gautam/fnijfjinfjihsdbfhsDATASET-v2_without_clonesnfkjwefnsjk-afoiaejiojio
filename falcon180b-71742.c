//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 1000
#define MAX_NAME_LEN 20

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
} Node;

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int num_nodes = 0;
int num_edges = 0;

void add_node(char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes exceeded.\n");
        return;
    }

    int id = num_nodes;
    strcpy(nodes[id].name, name);
    num_nodes++;
}

int get_node_id(char* name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return i;
        }
    }

    printf("Error: Node not found.\n");
    return -1;
}

void add_edge(int from, int to, int weight) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges exceeded.\n");
        return;
    }

    edges[num_edges].from = from;
    edges[num_edges].to = to;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_topology() {
    printf("Topology:\n");

    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s\n", i, nodes[i].name);
    }

    printf("\nEdges:\n");

    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: %d -> %d (weight: %d)\n", i, edges[i].from, edges[i].to, edges[i].weight);
    }
}

int main() {
    add_node("Node A");
    add_node("Node B");
    add_node("Node C");

    add_edge(0, 1, 10);
    add_edge(1, 2, 20);

    print_topology();

    return 0;
}