//Code Llama-13B DATASET v1.0 Category: Graph Coloring Problem ; Style: decentralized
// Decentralized Graph Coloring Problem Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
    int num_nodes;
    int num_edges;
    int nodes[MAX_NODES];
    int edges[MAX_EDGES][2];
    bool visited[MAX_NODES];
    int colors[MAX_NODES];
} Graph;

// Function to print the graph
void print_graph(Graph *graph) {
    int i;
    for (i = 0; i < graph->num_nodes; i++) {
        printf("%d: ", graph->nodes[i]);
        int j;
        for (j = 0; j < graph->num_edges; j++) {
            if (graph->edges[j][0] == graph->nodes[i]) {
                printf("%d ", graph->edges[j][1]);
            }
        }
        printf("\n");
    }
}

// Function to check if a color is safe for a node
bool is_safe(Graph *graph, int node, int color) {
    int i;
    for (i = 0; i < graph->num_edges; i++) {
        if (graph->edges[i][0] == node) {
            if (graph->colors[graph->edges[i][1]] == color) {
                return false;
            }
        }
    }
    return true;
}

// Function to color a graph
void color_graph(Graph *graph) {
    int i;
    for (i = 0; i < graph->num_nodes; i++) {
        int j;
        for (j = 0; j < graph->num_nodes; j++) {
            if (is_safe(graph, graph->nodes[i], j)) {
                graph->colors[graph->nodes[i]] = j;
                break;
            }
        }
    }
}

int main() {
    Graph graph = {
        .num_nodes = 5,
        .num_edges = 6,
        .nodes = {0, 1, 2, 3, 4},
        .edges = {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}, {4, 1}},
        .visited = {false, false, false, false, false},
        .colors = {0, 0, 0, 0, 0}
    };

    print_graph(&graph);

    color_graph(&graph);

    printf("Colors: ");
    for (int i = 0; i < graph.num_nodes; i++) {
        printf("%d ", graph.colors[i]);
    }
    printf("\n");

    return 0;
}