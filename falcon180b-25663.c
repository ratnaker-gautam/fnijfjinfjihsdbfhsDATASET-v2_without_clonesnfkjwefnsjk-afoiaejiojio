//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define NODE_NAME_LEN 20
#define EDGE_NAME_LEN 50

typedef struct {
    char name[NODE_NAME_LEN];
    int id;
    int edges_count;
    int edges[MAX_EDGES];
} Node;

typedef struct {
    char name[EDGE_NAME_LEN];
    int start_node_id;
    int end_node_id;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

int node_count = 0;
int edge_count = 0;

void add_node(char* name) {
    strcpy(nodes[node_count].name, name);
    nodes[node_count].id = node_count;
    nodes[node_count].edges_count = 0;
    node_count++;
}

void add_edge(char* name, int start_node_id, int end_node_id, int weight) {
    strcpy(edges[edge_count].name, name);
    edges[edge_count].start_node_id = start_node_id;
    edges[edge_count].end_node_id = end_node_id;
    edges[edge_count].weight = weight;
    edge_count++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < node_count; i++) {
        printf("%d. %s\n", i, nodes[i].name);
    }
}

void print_edges() {
    printf("\nEdges:\n");
    for (int i = 0; i < edge_count; i++) {
        printf("%d. %s (%d->%d, weight: %d)\n", i, edges[i].name, edges[i].start_node_id, edges[i].end_node_id, edges[i].weight);
    }
}

int main() {
    // Example usage
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");

    add_edge("Edge 1", 0, 1, 10);
    add_edge("Edge 2", 0, 2, 20);
    add_edge("Edge 3", 1, 2, 30);
    add_edge("Edge 4", 2, 3, 40);

    print_nodes();
    print_edges();

    return 0;
}