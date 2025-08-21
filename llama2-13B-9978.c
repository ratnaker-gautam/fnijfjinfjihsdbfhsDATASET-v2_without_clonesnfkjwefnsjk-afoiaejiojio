//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NODES 1000
#define EDGE_WEIGHT_MAX 100

typedef struct node {
    int weight;
    int neighbors[MAX_NODES];
} node_t;

typedef struct graph {
    node_t *nodes;
    int num_nodes;
} graph_t;

void init_graph(graph_t *g);
void add_node(graph_t *g, int weight);
void add_edge(graph_t *g, int u, int v, int weight);
void print_graph(graph_t *g);

int main() {
    srand(time(NULL));

    graph_t *g = calloc(1, sizeof(graph_t));
    init_graph(g);

    int num_edges = 10;
    int edge_weight_min = 1, edge_weight_max = 10;
    for (int i = 0; i < num_edges; i++) {
        int u = rand() % MAX_NODES;
        int v = rand() % MAX_NODES;
        int weight = rand() % (edge_weight_max - edge_weight_min) + edge_weight_min;
        add_edge(g, u, v, weight);
    }

    print_graph(g);

    return 0;
}

void init_graph(graph_t *g) {
    g->nodes = calloc(MAX_NODES, sizeof(node_t));
    g->num_nodes = 0;
}

void add_node(graph_t *g, int weight) {
    node_t *node = calloc(1, sizeof(node_t));
    node->weight = weight;
    g->nodes[g->num_nodes] = *node;
    g->num_nodes++;
}

void add_edge(graph_t *g, int u, int v, int weight) {
    g->nodes[u].neighbors[g->nodes[u].weight] = v;
    g->nodes[v].neighbors[g->nodes[v].weight] = u;
    g->nodes[u].weight++;
    g->nodes[v].weight++;
}

void print_graph(graph_t *g) {
    for (int i = 0; i < g->num_nodes; i++) {
        node_t *node = &g->nodes[i];
        printf("Node %d: weight %d, neighbors: ", i, node->weight);
        for (int j = 0; j < node->weight; j++) {
            printf("%d ", node->neighbors[j]);
        }
        printf("\n");
    }
}