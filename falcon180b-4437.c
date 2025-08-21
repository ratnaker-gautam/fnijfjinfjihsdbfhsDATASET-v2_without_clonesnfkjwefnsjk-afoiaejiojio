//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    char name[20];
    int connections;
} Node;

typedef struct {
    int start;
    int end;
} Edge;

int num_nodes = 0;
Node nodes[MAX_NODES];
int num_edges = 0;
Edge edges[MAX_EDGES];

void add_node(char *name) {
    nodes[num_nodes].id = num_nodes;
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].connections = 0;
    num_nodes++;
}

int find_node(char *name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_edge(int start, int end) {
    edges[num_edges].start = start;
    edges[num_edges].end = end;
    num_edges++;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%d - %s\n", nodes[i].id, nodes[i].name);
    }
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: %d -> %d\n", i, edges[i].start, edges[i].end);
    }
}

int main() {
    // Add nodes
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");

    // Add edges
    add_edge(0, 1);
    add_edge(1, 2);

    // Print nodes and edges
    print_nodes();
    print_edges();

    return 0;
}