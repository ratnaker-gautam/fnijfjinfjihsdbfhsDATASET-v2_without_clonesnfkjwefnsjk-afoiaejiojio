//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 100
#define MAX_EDGE_WEIGHT 1000

typedef struct {
    int id;
    char name[20];
    int degree;
} Node;

typedef struct {
    int source;
    int destination;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes;
int num_edges;

void add_node(Node *node) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes exceeded.\n");
        exit(1);
    }
    strcpy(node->name, "");
    node->id = num_nodes++;
}

void add_edge(Edge *edge) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges exceeded.\n");
        exit(1);
    }
    edges[num_edges++] = *edge;
}

int get_node_id(char *name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return nodes[i].id;
        }
    }
    return -1;
}

void print_graph() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%d: %s\n", nodes[i].id, nodes[i].name);
    }
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d (%d)\n", edges[i].source, edges[i].destination, edges[i].weight);
    }
}

int main() {
    srand(time(NULL));

    num_nodes = 0;
    num_edges = 0;

    add_node(&(nodes[num_nodes]));
    add_node(&(nodes[num_nodes]));
    add_node(&(nodes[num_nodes]));
    add_node(&(nodes[num_nodes]));
    add_node(&(nodes[num_nodes]));

    add_edge(&(edges[num_edges]));
    add_edge(&(edges[num_edges]));
    add_edge(&(edges[num_edges]));
    add_edge(&(edges[num_edges]));
    add_edge(&(edges[num_edges]));

    print_graph();

    return 0;
}