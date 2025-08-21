//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 50

typedef struct Graph {
    int vertices;
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
} Graph;

void initializeGraph(Graph* graph, int vertices) {
    graph->vertices = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            graph->adjacencyMatrix[i][j] = 0;
        }
    }
}

void addEdge(Graph* graph, int src, int dest) {
    graph->adjacencyMatrix[src][dest] = 1;
    graph->adjacencyMatrix[dest][src] = 1;  // undirected graph
}

bool canColorVertex(Graph* graph, int vertex, int color[], int c) {
    for (int i = 0; i < graph->vertices; i++) {
        if (graph->adjacencyMatrix[vertex][i] == 1 && color[i] == c) {
            return false;
        }
    }
    return true;
}

bool graphColorUtil(Graph* graph, int m, int color[], int vertex) {
    if (vertex == graph->vertices) {
        return true; // All vertices are colored
    }

    for (int c = 1; c <= m; c++) {
        if (canColorVertex(graph, vertex, color, c)) {
            color[vertex] = c;

            if (graphColorUtil(graph, m, color, vertex + 1)) {
                return true;
            }

            color[vertex] = 0; // Backtrack
        }
    }
    return false;
}

bool graphColoring(Graph* graph, int m) {
    int* color = (int*)malloc(graph->vertices * sizeof(int));
    for (int i = 0; i < graph->vertices; i++) {
        color[i] = 0; // No color assigned
    }

    if (graphColorUtil(graph, m, color, 0)) {
        printf("Coloring is possible with %d colors: ", m);
        for (int i = 0; i < graph->vertices; i++) {
            printf("%d ", color[i]);
        }
        printf("\n");
        free(color);
        return true;
    } else {
        printf("Coloring is not possible with %d colors.\n", m);
        free(color);
        return false;
    }
}

int main() {
    Graph graph;
    initializeGraph(&graph, 5);

    // Example graph: add edges
    addEdge(&graph, 0, 1);
    addEdge(&graph, 0, 2);
    addEdge(&graph, 1, 2);
    addEdge(&graph, 1, 3);
    addEdge(&graph, 2, 4);
    addEdge(&graph, 3, 4);

    int m = 3; // Number of colors
    graphColoring(&graph, m);

    return 0;
}