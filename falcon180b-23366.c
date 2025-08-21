//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>

#define MAX_NODES 100
#define MAX_EDGES 1000
#define INF INT_MAX

typedef struct edge {
    int from;
    int to;
    int weight;
} Edge;

typedef struct node {
    int id;
    int degree;
    Edge edges[MAX_EDGES];
} Node;

Node nodes[MAX_NODES];
int num_nodes = 0;
int num_edges = 0;

void add_node() {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes exceeded.\n");
        exit(1);
    }
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].degree = 0;
    num_nodes++;
}

void add_edge(int from, int to, int weight) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Maximum number of edges exceeded.\n");
        exit(1);
    }
    Edge e = {from, to, weight};
    nodes[from].edges[nodes[from].degree++] = e;
    nodes[to].edges[nodes[to].degree++] = e;
    num_edges++;
}

void print_graph() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d:\n", i);
        for (int j = 0; j < nodes[i].degree; j++) {
            printf("- Edge %d: (%d, %d, %d)\n", j, nodes[i].edges[j].from, nodes[i].edges[j].to, nodes[i].edges[j].weight);
        }
    }
}

int main() {
    add_node();
    add_node();
    add_edge(0, 1, 10);
    add_edge(0, 2, 20);
    add_edge(1, 2, 30);
    add_edge(1, 3, 40);
    add_edge(2, 3, 50);
    print_graph();
    return 0;
}