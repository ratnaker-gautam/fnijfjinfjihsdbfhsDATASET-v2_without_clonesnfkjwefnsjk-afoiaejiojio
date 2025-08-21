//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 50
#define MIN_COLOR 0
#define MAX_COLOR 5

typedef struct {
    int adj_matrix[MAX_VERTICES][MAX_VERTICES];
    int color[MAX_VERTICES];
} Graph;

void dfs(Graph *g, int v, int c) {
    g->color[v] = c;

    for (int i = 0; i < MAX_VERTICES; i++) {
        if (g->adj_matrix[v][i] && g->color[i] == -1) {
            dfs(g, i, (c + 1) % (MAX_COLOR + 1));
        } else if (g->color[i] != -1 && g->color[i] == c) {
            fprintf(stderr, "Graph is not 3-colorable.\n");
            exit(1);
        }
    }
}

void add_edge(Graph *g, int v1, int v2) {
    g->adj_matrix[v1][v2] = 1;
    g->adj_matrix[v2][v1] = 1;
}

int main() {
    Graph g = {0};

    // Create a simple undirected graph
    add_edge(&g, 0, 1);
    add_edge(&g, 0, 2);
    add_edge(&g, 1, 2);
    add_edge(&g, 2, 3);

    // Initialize vertex colors to -1
    for (int i = 0; i < MAX_VERTICES; i++) {
        g.color[i] = -1;
    }

    // Color vertices using DFS algorithm
    for (int i = 0; i < MAX_VERTICES && g.color[i] == -1; i++) {
        dfs(&g, i, MIN_COLOR);
    }

    // Print vertex colors
    printf("Vertex colors:\n");
    for (int i = 0; i < MAX_VERTICES; i++) {
        printf("Vertex %d is colored %d.\n", i, g.color[i]);
    }

    return 0;
}