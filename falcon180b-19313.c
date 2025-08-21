//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct node {
    int id;
    char name[20];
    double x, y;
} Node;

typedef struct edge {
    int source, dest;
    double weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes, num_edges;

void add_node(int id, char* name, double x, double y) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].x = x;
    nodes[num_nodes].y = y;
    num_nodes++;
}

void add_edge(int source, int dest, double weight) {
    edges[num_edges].source = source;
    edges[num_edges].dest = dest;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_nodes() {
    int i;
    for (i = 0; i < num_nodes; i++) {
        printf("%d %s (%lf, %lf)\n", nodes[i].id, nodes[i].name, nodes[i].x, nodes[i].y);
    }
}

void print_edges() {
    int i;
    for (i = 0; i < num_edges; i++) {
        printf("%d -> %d (%lf)\n", edges[i].source, edges[i].dest, edges[i].weight);
    }
}

int main() {
    int i;

    // Add nodes
    add_node(1, "Node 1", 0.0, 0.0);
    add_node(2, "Node 2", 1.0, 0.0);
    add_node(3, "Node 3", 2.0, 0.0);
    add_node(4, "Node 4", 3.0, 0.0);
    add_node(5, "Node 5", 4.0, 0.0);

    // Add edges
    add_edge(1, 2, 1.0);
    add_edge(2, 3, 1.0);
    add_edge(3, 4, 1.0);
    add_edge(4, 5, 1.0);

    // Print nodes and edges
    printf("Nodes:\n");
    print_nodes();
    printf("\nEdges:\n");
    print_edges();

    return 0;
}