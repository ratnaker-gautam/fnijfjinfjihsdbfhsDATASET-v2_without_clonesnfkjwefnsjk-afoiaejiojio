//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define INFINITY 99999
#define MAX_VERTICES 10

typedef struct {
    int vertices[MAX_VERTICES];
    int edges[MAX_VERTICES][MAX_VERTICES];
    int vertexCount;
} Graph;

void addVertex(Graph *graph, int vertex) {
    if (graph->vertexCount < MAX_VERTICES) {
        graph->vertices[graph->vertexCount++] = vertex;
        for (int i = 0; i < MAX_VERTICES; ++i) {
            graph->edges[graph->vertexCount - 1][i] = 0;
            graph->edges[i][graph->vertexCount - 1] = 0;
        }
    }
}

void addEdge(Graph *graph, int from, int to) {
    graph->edges[from][to] = 1;
    graph->edges[to][from] = 1;
}

bool isColorSafe(int vertex, Graph *graph, int *colors, int color) {
    for (int i = 0; i < graph->vertexCount; ++i) {
        if (graph->edges[vertex][i] && colors[i] == color) {
            return false;
        }
    }
    return true;
}

bool graphColorUtil(Graph *graph, int m, int *colors, int vertex) {
    if (vertex == graph->vertexCount) {
        return true; // Solution found
    }
    for (int c = 1; c <= m; ++c) {
        if (isColorSafe(vertex, graph, colors, c)) {
            colors[vertex] = c;
            if (graphColorUtil(graph, m, colors, vertex + 1)) {
                return true;
            }
            colors[vertex] = 0; // Backtrack
        }
    }
    return false;
}

void printColors(int *colors, int vertexCount) {
    printf("Coloring:\n");
    for (int i = 0; i < vertexCount; i++) {
        printf("Vertex %d -> Color %d\n", i, colors[i]);
    }
}

int main() {
    Graph graph;
    graph.vertexCount = 0;

    // A dreamlike and abstract creation of a graph
    addVertex(&graph, 0); // A thinking cloud
    addVertex(&graph, 1); // A whispering star
    addVertex(&graph, 2); // A dancing flame
    addVertex(&graph, 3); // A paper boat in the sky
    addVertex(&graph, 4); // A heart beating in silence

    // Connecting the surreal thoughts with edges
    addEdge(&graph, 0, 1); // Cloud whispers to star
    addEdge(&graph, 1, 2); // Star dances with flame
    addEdge(&graph, 2, 3); // Flame takes a boat ride
    addEdge(&graph, 3, 4); // Boat drifts to heart
    addEdge(&graph, 4, 0); // Heart calls out to cloud
    addEdge(&graph, 1, 4); // Star loves the heart
    addEdge(&graph, 2, 0); // Flame flickers for the cloud

    int m = 3; // The number of colors
    int colors[MAX_VERTICES] = {0};

    if (graphColorUtil(&graph, m, colors, 0)) {
        printColors(colors, graph.vertexCount);
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}