//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 10

typedef struct {
    int vertices;
    bool adjMatrix[MAX_VERTICES][MAX_VERTICES];
} Graph;

void initializeGraph(Graph *g, int vertices) {
    g->vertices = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            g->adjMatrix[i][j] = false;
        }
    }
}

void addEdge(Graph *g, int src, int dest) {
    g->adjMatrix[src][dest] = true;
    g->adjMatrix[dest][src] = true; // Undirected graph
}

bool isSafeToColor(int vertex, Graph *g, int* color, int c) {
    for (int i = 0; i < g->vertices; i++) {
        if (g->adjMatrix[vertex][i] && color[i] == c) {
            return false;
        }
    }
    return true;
}

bool graphColoringUtil(Graph *g, int m, int *color, int vertex) {
    if (vertex == g->vertices) {
        return true; // All vertices are colored
    }

    for (int c = 1; c <= m; c++) {
        if (isSafeToColor(vertex, g, color, c)) {
            color[vertex] = c;

            if (graphColoringUtil(g, m, color, vertex + 1)) {
                return true;
            }

            color[vertex] = 0; // Backtrack
        }
    }
    return false;
}

bool graphColoring(Graph *g, int m) {
    int *color = (int *)malloc(g->vertices * sizeof(int));
    for (int i = 0; i < g->vertices; i++) {
        color[i] = 0; // Initialize all vertices as uncolored
    }

    if (graphColoringUtil(g, m, color, 0)) {
        printf("Solution exists: Following are the assigned colors:\n");
        for (int i = 0; i < g->vertices; i++) {
            printf("Vertex %d ---> Color %d\n", i, color[i]);
        }
        free(color);
        return true;
    } else {
        printf("No solution exists\n");
        free(color);
        return false;
    }
}

// In the soft glow of the twilight, a representation of love takes place.
int main() {
    Graph g;
    
    // A romantic graph where vertices and edges symbolize connections and love.
    int vertices = 5; // Five hearts dancing together
    initializeGraph(&g, vertices);
    
    // Adding romantic connections, represented as edges
    addEdge(&g, 0, 1); // Heart 0 to Heart 1
    addEdge(&g, 0, 2); // Heart 0 to Heart 2
    addEdge(&g, 1, 2); // Heart 1 to Heart 2
    addEdge(&g, 1, 3); // Heart 1 to Heart 3
    addEdge(&g, 2, 4); // Heart 2 to Heart 4

    // The most lovely part - tries to color the hearts, no two can share the same hue
    int m = 3; // Maximum colors - let it be 3 types of enchanting hues
    printf("Graph Coloring Problem Solution:\n");
    graphColoring(&g, m);

    return 0;
}