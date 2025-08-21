//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 50
#define INFINITY 9999

typedef struct {
    int edges[MAX_NODES][MAX_NODES];
    int num_nodes;
} Graph;

typedef struct {
    int color[MAX_NODES];
} Coloring;

void initialize_graph(Graph* g, int nodes) {
    g->num_nodes = nodes;
    for (int i = 0; i < nodes; i++)
        for (int j = 0; j < nodes; j++)
            g->edges[i][j] = 0;
}

void add_edge(Graph* g, int src, int dest) {
    if (src < g->num_nodes && dest < g->num_nodes) {
        g->edges[src][dest] = 1;
        g->edges[dest][src] = 1; // Undirected graph
    }
}

int is_safe(Graph* g, Coloring* c, int node, int col) {
    for (int i = 0; i < g->num_nodes; i++) {
        if (g->edges[node][i] == 1 && c->color[i] == col)
            return 0;
    }
    return 1;
}

int graph_coloring_util(Graph* g, Coloring* c, int node, int m) {
    if (node == g->num_nodes) {
        return 1; 
    }

    for (int col = 1; col <= m; col++) {
        if (is_safe(g, c, node, col)) {
            c->color[node] = col;

            if (graph_coloring_util(g, c, node + 1, m))
                return 1;

            c->color[node] = 0; // Backtrack
        }
    }
    return 0;
}

void graph_coloring(Graph* g, int m) {
    Coloring c;
    for (int i = 0; i < g->num_nodes; i++)
        c.color[i] = 0;

    if (graph_coloring_util(g, &c, 0, m) == 0) {
        printf("No solution exists for %d colors.\n", m);
    } else {
        printf("Solution using %d colors:\n", m);
        for (int i = 0; i < g->num_nodes; i++)
            printf("Node %d -> Color %d\n", i, c.color[i]);
    }
}

int main() {
    Graph g;
    initialize_graph(&g, 5);

    // Adding edges to the graph; This graph represents a simple cycle
    add_edge(&g, 0, 1);
    add_edge(&g, 1, 2);
    add_edge(&g, 2, 3);
    add_edge(&g, 3, 4);
    add_edge(&g, 4, 0); // Closing the cycle

    int colors = 3; // Supply number of colors to use
    graph_coloring(&g, colors);

    return 0;
}