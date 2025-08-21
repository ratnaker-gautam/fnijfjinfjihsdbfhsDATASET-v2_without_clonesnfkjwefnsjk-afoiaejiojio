//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100

typedef struct {
    int vertices[MAX_VERTICES];
    int size;
} Graph;

void initGraph(Graph* g, int size) {
    g->size = size;
    for (int i = 0; i < size; i++) {
        g->vertices[i] = 0; // 0 means not colored
    }
}

bool canColor(Graph* g, int vertex, int color, int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES]) {
    for (int i = 0; i < g->size; i++) {
        if (adjacencyMatrix[vertex][i] && g->vertices[i] == color) {
            return false;
        }
    }
    return true;
}

bool graphColoringUtil(Graph* g, int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES], int m, int vertex) {
    if (vertex == g->size) {
        return true; // All vertices are assigned a color
    }

    for (int color = 1; color <= m; color++) {
        if (canColor(g, vertex, color, adjacencyMatrix)) {
            g->vertices[vertex] = color;

            if (graphColoringUtil(g, adjacencyMatrix, m, vertex + 1)) {
                return true;
            }

            // Backtrack
            g->vertices[vertex] = 0;
        }
    }
    return false; // No solution found
}

void graphColoring(int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES], int vertices, int m) {
    Graph g;
    initGraph(&g, vertices);

    if (graphColoringUtil(&g, adjacencyMatrix, m, 0)) {
        printf("Solution exists: Following are the assigned colors:\n");
        for (int i = 0; i < g.size; i++) {
            printf("Vertex %d ---> Color %d\n", i, g.vertices[i]);
        }
    } else {
        printf("No solution exists for the given graph.\n");
    }
}

int main() {
    int vertices = 4; // Number of vertices in the graph
    int m = 3; // Number of colors
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES] = {
        {0, 1, 1, 1},
        {1, 0, 0, 1},
        {1, 0, 0, 1},
        {1, 1, 1, 0} 
    };

    graphColoring(adjacencyMatrix, vertices, m);

    return 0;
}