//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 500

typedef struct {
    char name[20];
    int id;
    int num_edges;
    int *edges;
} Node;

typedef struct {
    int node1;
    int node2;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int num_nodes = 0;
int num_edges = 0;

void add_node(char *name, int id) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = id;
    nodes[num_nodes].num_edges = 0;
    num_nodes++;
}

void add_edge(int node1, int node2, int weight) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges reached.\n");
        exit(1);
    }
    edges[num_edges].node1 = node1;
    edges[num_edges].node2 = node2;
    edges[num_edges].weight = weight;
    nodes[node1 - 1].num_edges++;
    nodes[node2 - 1].num_edges++;
    num_edges++;
}

void print_node(int i) {
    printf("Node %d: %s (ID: %d, Edges: %d)\n", i + 1, nodes[i].name, nodes[i].id, nodes[i].num_edges);
}

void print_edge(int i) {
    printf("Edge %d: (%d, %d, %d)\n", i + 1, edges[i].node1, edges[i].node2, edges[i].weight);
}

int main() {
    add_node("Sherlock Holmes", 1);
    add_node("Dr. John Watson", 2);
    add_node("Professor Moriarty", 3);

    add_edge(1, 2, 10);
    add_edge(2, 3, 20);
    add_edge(3, 1, 30);

    printf("Network Topology:\n");
    for (int i = 0; i < num_nodes; i++) {
        print_node(i);
    }
    for (int i = 0; i < num_edges; i++) {
        print_edge(i);
    }

    return 0;
}