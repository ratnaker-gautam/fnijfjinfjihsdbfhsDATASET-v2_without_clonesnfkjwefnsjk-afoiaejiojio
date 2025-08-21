//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 50

typedef struct {
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    int numberOfVertices;
} Graph;

void initGraph(Graph* g, int vertices) {
    g->numberOfVertices = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            g->adjacencyMatrix[i][j] = 0;
        }
    }
}

void addEdge(Graph* g, int src, int dest) {
    g->adjacencyMatrix[src][dest] = 1;
    g->adjacencyMatrix[dest][src] = 1;  // Undirected graph
}

void printGraph(const Graph* g) {
    for (int i = 0; i < g->numberOfVertices; i++) {
        printf("%d: ", i);
        for (int j = 0; j < g->numberOfVertices; j++) {
            if (g->adjacencyMatrix[i][j]) {
                printf("%d ", j);
            }
        }
        printf("\n");
    }
}

int isSafe(int** color, int v, int c, Graph* g) {
    for (int i = 0; i < g->numberOfVertices; i++)
        if (g->adjacencyMatrix[v][i] && color[i][0] == c)
            return 0;
    return 1;
}

int graphColorUtil(Graph* g, int m, int* color, int v) {
    if (v == g->numberOfVertices)
        return 1;

    for (int c = 1; c <= m; c++) {
        if (isSafe(color, v, c, g)) {
            color[v] = c;

            if (graphColorUtil(g, m, color, v + 1))
                return 1;

            color[v] = 0; // Backtracking
        }
    }
    return 0;
}

int graphColoring(Graph* g, int m) {
    int* color = (int*)malloc(g->numberOfVertices * sizeof(int));
    for (int i = 0; i < g->numberOfVertices; i++)
        color[i] = 0;

    if (graphColorUtil(g, m, color, 0) == 0) {
        printf("Solution does not exist\n");
        return 0;
    }

    printf("Solution exists: Following are the assigned colors:\n");
    for (int i = 0; i < g->numberOfVertices; i++)
        printf("Vertex %d ---> Color %d\n", i, color[i]);

    free(color);
    return 1;
}

int main() {
    Graph g;
    initGraph(&g, 5);

    addEdge(&g, 0, 1);
    addEdge(&g, 0, 2);
    addEdge(&g, 1, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 2, 3);
    addEdge(&g, 3, 4);

    printf("Graph adjacency list:\n");
    printGraph(&g);

    int m = 3; // Number of colors
    if (!graphColoring(&g, m)) {
        printf("No valid coloring found with %d colors.\n", m);
    }

    return 0;
}