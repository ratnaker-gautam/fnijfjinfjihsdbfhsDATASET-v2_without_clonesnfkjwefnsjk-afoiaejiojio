//Code Llama-13B DATASET v1.0 Category: Graph Coloring Problem ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_COLORS 5

typedef struct {
    int adj[MAX_NODES][MAX_NODES];
    int num_nodes;
    int num_colors;
    int color[MAX_NODES];
} Graph;

int is_safe(Graph* graph, int node, int color) {
    for (int i = 0; i < graph->num_nodes; i++) {
        if (graph->adj[node][i] && graph->color[i] == color) {
            return 0;
        }
    }
    return 1;
}

int color_graph(Graph* graph) {
    int color[MAX_NODES];
    memset(color, 0, sizeof(color));

    for (int node = 0; node < graph->num_nodes; node++) {
        for (int c = 1; c <= graph->num_colors; c++) {
            if (is_safe(graph, node, c)) {
                color[node] = c;
                break;
            }
        }
    }

    for (int node = 0; node < graph->num_nodes; node++) {
        graph->color[node] = color[node];
    }

    return 1;
}

int main() {
    Graph graph;
    graph.num_nodes = 5;
    graph.num_colors = 3;

    graph.adj[0][1] = 1;
    graph.adj[0][2] = 1;
    graph.adj[1][2] = 1;
    graph.adj[1][3] = 1;
    graph.adj[2][3] = 1;
    graph.adj[2][4] = 1;
    graph.adj[3][4] = 1;

    color_graph(&graph);

    for (int node = 0; node < graph.num_nodes; node++) {
        printf("%d ", graph.color[node]);
    }
    printf("\n");

    return 0;
}