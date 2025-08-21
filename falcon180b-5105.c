//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_NAME_LEN 20

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int num_edges;
    int *edges;
} Node;

typedef struct {
    int src;
    int dest;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(int id, char *name) {
    nodes[num_nodes].id = id;
    strncpy(nodes[num_nodes].name, name, MAX_NAME_LEN);
    nodes[num_nodes].num_edges = 0;
    nodes[num_nodes].edges = NULL;
    num_nodes++;
}

void add_edge(int src, int dest) {
    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    num_edges++;
    nodes[src].num_edges++;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s\n", nodes[i].id, nodes[i].name);
    }
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: %d -> %d\n", i, edges[i].src, edges[i].dest);
    }
}

int main() {
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_node(4, "Node 4");
    add_node(5, "Node 5");

    add_edge(1, 2);
    add_edge(1, 4);
    add_edge(2, 3);
    add_edge(2, 4);
    add_edge(3, 5);
    add_edge(4, 5);

    print_nodes();
    print_edges();

    return 0;
}