//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 10

typedef struct {
    int adjMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

void initializeGraph(Graph* g, int numVertices) {
    g->numVertices = numVertices;
    for (int i = 0; i < numVertices; i++) {
        for (int j = 0; j < numVertices; j++) {
            g->adjMatrix[i][j] = 0;
        }
    }
}

void addEdge(Graph* g, int src, int dest) {
    g->adjMatrix[src][dest] = 1;
    g->adjMatrix[dest][src] = 1; // undirected graph
}

bool isSafe(Graph* g, int vertex, int color[], int c) {
    for (int i = 0; i < g->numVertices; i++) {
        if (g->adjMatrix[vertex][i] == 1 && color[i] == c) {
            return false;
        }
    }
    return true;
}

bool graphColoringUtil(Graph* g, int m, int color[], int vertex) {
    if (vertex == g->numVertices) {
        return true;
    }

    for (int c = 1; c <= m; c++) {
        if (isSafe(g, vertex, color, c)) {
            color[vertex] = c;
            if (graphColoringUtil(g, m, color, vertex + 1)) {
                return true;
            }
            color[vertex] = 0;
        }
    }
    return false;
}

void printSolution(int color[], int n) {
    printf("Seating arrangement for a romantic dinner:\n");
    for (int i = 0; i < n; i++) {
        printf("Friend %d is seated at table %d\n", i + 1, color[i]);
    }
}

bool graphColoring(Graph* g, int m) {
    int* color = (int*)malloc(g->numVertices * sizeof(int));
    for (int i = 0; i < g->numVertices; i++) {
        color[i] = 0;
    }

    if (!graphColoringUtil(g, m, color, 0)) {
        printf("No solution exists for the romantic dinner seating arrangement.\n");
        free(color);
        return false;
    }

    printSolution(color, g->numVertices);
    free(color);
    return true;
}

int main() {
    Graph g;
    int numFriends = 6; // total friends are 6
    initializeGraph(&g, numFriends);

    // Adding some disagreements (like love triangles)
    addEdge(&g, 0, 1);
    addEdge(&g, 0, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 2, 3);
    addEdge(&g, 3, 4);
    addEdge(&g, 4, 5);

    // Attempt to color the graph with 3 colors (tables)
    int numTables = 3;

    if (graphColoring(&g, numTables)) {
        printf("The romantic dinner plan was successful!\n");
    } else {
        printf("Alas! Love is complicated, and there can be no harmonious dinner.\n");
    }
    
    return 0;
}