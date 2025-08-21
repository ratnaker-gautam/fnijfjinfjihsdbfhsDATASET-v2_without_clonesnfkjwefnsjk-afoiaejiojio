//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    char name[20];
} Node;

typedef struct {
    int source;
    int destination;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes, num_edges;

void add_node(int id, char* name) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    num_nodes++;
}

void add_edge(int source, int destination, int weight) {
    edges[num_edges].source = source;
    edges[num_edges].destination = destination;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_nodes() {
    for(int i=0; i<num_nodes; i++) {
        printf("Node %d: %s\n", nodes[i].id, nodes[i].name);
    }
}

void print_edges() {
    for(int i=0; i<num_edges; i++) {
        printf("Edge %d: %d -> %d (Weight: %d)\n", i+1, edges[i].source, edges[i].destination, edges[i].weight);
    }
}

void print_network_topology() {
    printf("Network Topology:\n");
    print_nodes();
    print_edges();
}

int main() {
    // Example usage
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_node(4, "Node 4");

    add_edge(1, 2, 10);
    add_edge(2, 3, 20);
    add_edge(3, 4, 30);

    print_network_topology();

    return 0;
}