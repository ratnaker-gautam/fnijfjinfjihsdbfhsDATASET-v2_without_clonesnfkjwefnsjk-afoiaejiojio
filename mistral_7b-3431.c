//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#define MAX_VERTICES 100
#define MAX_COLOR 7

typedef struct {
    int adjMat[MAX_VERTICES][MAX_VERTICES];
    int color[MAX_VERTICES];
} Graph;

void initGraph(Graph *g) {
    int i, j;
    for (i = 0; i < MAX_VERTICES; i++) {
        for (j = 0; j < MAX_VERTICES; j++) {
            g->adjMat[i][j] = 0;
        }
        g->color[i] = -1;
    }
}

void addEdge(Graph *g, int u, int v) {
    g->adjMat[u][v] = 1;
    g->adjMat[v][u] = 1;
}

void dfs(Graph *g, int u, int c) {
    int i;
    g->color[u] = c;

    for (i = 0; i < MAX_VERTICES; i++) {
        if (g->adjMat[u][i] && g->color[i] == -1) {
            dfs(g, i, (c + 1) % MAX_COLOR);
        } else if (g->color[i] != -1 && g->color[i] == c) {
            printf("Graph has no valid coloring.\n");
            exit(1);
        }
    }
}

void graphColoring(Graph *g, int src) {
    int i;

    for (i = 0; i < MAX_COLOR; i++) {
        dfs(g, src, i);
        if (g->color[src] != -1) {
            break;
        }
    }
}

int main() {
    Graph g;
    int i, j, u, v;

    initGraph(&g);

    addEdge(&g, 0, 1); addEdge(&g, 0, 2);
    addEdge(&g, 1, 2); addEdge(&g, 1, 3);
    addEdge(&g, 2, 3); addEdge(&g, 2, 4);
    addEdge(&g, 3, 4); addEdge(&g, 3, 5);
    addEdge(&g, 4, 5);

    u = 0;
    graphColoring(&g, u);

    printf("Graph Coloring:\n");
    for (i = 0; i < MAX_VERTICES; i++) {
        printf("Vertex %d is colored %d\n", i, g.color[i]);
    }

    return 0;
}