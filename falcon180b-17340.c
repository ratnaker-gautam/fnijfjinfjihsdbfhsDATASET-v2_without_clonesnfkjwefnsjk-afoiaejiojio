//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000
#define MAX_LABEL_LENGTH 50

typedef struct {
    int node1;
    int node2;
    char label[MAX_LABEL_LENGTH];
} Edge;

int num_nodes = 0;
int num_edges = 0;
Edge edges[MAX_EDGES];

void add_node(char* label) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes exceeded.\n");
        exit(1);
    }
    int len = strlen(label);
    if (len >= MAX_LABEL_LENGTH) {
        printf("Error: Node label too long.\n");
        exit(1);
    }
    strcpy(edges[num_edges].label, label);
    edges[num_edges].node1 = num_nodes;
    edges[num_nodes].node2 = -1;
    num_nodes++;
    num_edges++;
}

void add_edge(int node1, int node2, char* label) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges exceeded.\n");
        exit(1);
    }
    int len = strlen(label);
    if (len >= MAX_LABEL_LENGTH) {
        printf("Error: Edge label too long.\n");
        exit(1);
    }
    strcpy(edges[num_edges].label, label);
    edges[num_edges].node1 = node1;
    edges[num_edges].node2 = node2;
    num_edges++;
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: (%d,%d) - %s\n", i+1, edges[i].node1, edges[i].node2, edges[i].label);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_edge(0, 1, "Edge 1");
    print_edges();
    return 0;
}