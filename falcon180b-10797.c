//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 1000
#define MAX_NAME_LEN 50

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
} Node;

typedef struct {
    int from;
    int to;
} Edge;

int num_nodes = 0;
Node nodes[MAX_NODES];
int num_edges = 0;
Edge edges[MAX_EDGES];

int add_node(char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Too many nodes\n");
        return -1;
    }
    Node* new_node = &nodes[num_nodes];
    strcpy(new_node->name, name);
    new_node->id = num_nodes;
    num_nodes++;
    return num_nodes - 1;
}

int add_edge(int from, int to) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Too many edges\n");
        return -1;
    }
    Edge* new_edge = &edges[num_edges];
    new_edge->from = from;
    new_edge->to = to;
    num_edges++;
    return num_edges - 1;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d: %s\n", i, nodes[i].name);
    }
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d\n", edges[i].from, edges[i].to);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_edge(0, 1);
    add_edge(1, 2);
    add_edge(2, 0);
    print_nodes();
    print_edges();
    return 0;
}