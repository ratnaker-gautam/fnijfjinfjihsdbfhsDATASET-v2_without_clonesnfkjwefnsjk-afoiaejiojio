//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
    int id;
    char name[50];
    bool is_router;
} node_t;

typedef struct {
    int src_id;
    int dest_id;
    int weight;
} edge_t;

node_t nodes[MAX_NODES];
edge_t edges[MAX_EDGES];

int node_count = 0;
int edge_count = 0;

void add_node(int id, char* name, bool is_router) {
    nodes[node_count].id = id;
    strcpy(nodes[node_count].name, name);
    nodes[node_count].is_router = is_router;
    node_count++;
}

void add_edge(int src_id, int dest_id, int weight) {
    edges[edge_count].src_id = src_id;
    edges[edge_count].dest_id = dest_id;
    edges[edge_count].weight = weight;
    edge_count++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < node_count; i++) {
        printf("ID: %d, Name: %s, Is Router: %s\n", nodes[i].id, nodes[i].name, nodes[i].is_router? "Yes" : "No");
    }
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < edge_count; i++) {
        printf("Source ID: %d, Destination ID: %d, Weight: %d\n", edges[i].src_id, edges[i].dest_id, edges[i].weight);
    }
}

int main() {
    // Add nodes
    add_node(1, "Node 1", true);
    add_node(2, "Node 2", false);
    add_node(3, "Node 3", false);
    add_node(4, "Node 4", false);

    // Add edges
    add_edge(1, 2, 10);
    add_edge(1, 3, 20);
    add_edge(2, 4, 30);

    print_nodes();
    print_edges();

    return 0;
}