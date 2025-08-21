//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000

typedef struct {
    int id;
    char name[20];
    int x, y;
} Node;

typedef struct {
    int id;
    int from, to;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0, num_edges = 0;

void add_node(int id, char* name, int x, int y) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].x = x;
    nodes[num_nodes].y = y;
    num_nodes++;
}

void add_edge(int id, int from, int to, int weight) {
    edges[num_edges].id = id;
    edges[num_edges].from = from;
    edges[num_edges].to = to;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d. %s (%d,%d)\n", nodes[i].id, nodes[i].name, nodes[i].x, nodes[i].y);
    }
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%d. From %d to %d with weight %d\n", edges[i].id, edges[i].from, edges[i].to, edges[i].weight);
    }
}

int main() {
    // Add nodes
    add_node(1, "Node 1", 0, 0);
    add_node(2, "Node 2", 1, 0);
    add_node(3, "Node 3", 2, 0);
    add_node(4, "Node 4", 3, 0);
    add_node(5, "Node 5", 0, 1);
    add_node(6, "Node 6", 1, 1);
    add_node(7, "Node 7", 2, 1);
    add_node(8, "Node 8", 3, 1);

    // Add edges
    add_edge(1, 1, 2, 1);
    add_edge(2, 2, 3, 1);
    add_edge(3, 3, 4, 1);
    add_edge(4, 4, 1, 1);
    add_edge(5, 5, 6, 1);
    add_edge(6, 6, 7, 1);
    add_edge(7, 7, 8, 1);
    add_edge(8, 8, 5, 1);

    // Print nodes and edges
    print_nodes();
    print_edges();

    return 0;
}