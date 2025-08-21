//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_EDGES 2000

typedef struct {
    int node1;
    int node2;
    int weight;
} Edge;

typedef struct {
    int node;
    int parent;
    int rank;
} Node;

void init_graph(Edge edges[], int num_edges) {
    int i;
    for (i = 0; i < num_edges; i++) {
        edges[i].node1 = rand() % MAX_NODES;
        edges[i].node2 = rand() % MAX_NODES;
        edges[i].weight = rand() % 10;
    }
}

void kruskal(Edge edges[], int num_edges, int num_nodes) {
    int i, j, k;
    Node nodes[num_nodes];

    for (i = 0; i < num_nodes; i++) {
        nodes[i].node = i;
        nodes[i].parent = -1;
        nodes[i].rank = rand() % num_nodes;
    }

    int num_components = num_nodes;

    for (i = 0; i < num_edges; i++) {
        if (nodes[edges[i].node1].parent!= nodes[edges[i].node2].parent) {
            if (nodes[edges[i].node1].rank > nodes[edges[i].node2].rank) {
                nodes[edges[i].node2].parent = nodes[edges[i].node1].parent;
            } else {
                nodes[edges[i].node1].parent = nodes[edges[i].node2].parent;
            }
            num_components--;
        }
    }

    printf("Minimum Spanning Tree found with %d components\n", num_components);
}

int main() {
    srand(time(NULL));

    Edge edges[MAX_EDGES];
    int num_edges = rand() % MAX_EDGES;

    init_graph(edges, num_edges);

    kruskal(edges, num_edges, MAX_NODES);

    return 0;
}