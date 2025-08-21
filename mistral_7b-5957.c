//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_VERTICES 100
#define MIN_COLOR 0
#define MAX_COLOR INT_MAX

typedef struct {
    int adjMat[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

void initializeGraph(Graph *graph) {
    graph->numVertices = 0;
    memset(graph->adjMat, 0, sizeof(graph->adjMat));
}

void addEdge(Graph *graph, int source, int destination) {
    graph->adjMat[source][destination] = 1;
    graph->adjMat[destination][source] = 1;
    graph->numVertices++;
}

void depthFirstSearch(Graph *graph, int source, int color, int *minColor) {
    bool visited[MAX_VERTICES] = { false };
    int neighborColor[MAX_VERTICES] = { 0 };

    visited[source] = true;
    *minColor = (color < *minColor) ? color : *minColor;

    for (int i = 0; i < graph->numVertices; i++) {
        if (graph->adjMat[source][i] && !visited[i]) {
            int neighborColorTemp = neighborColor[i];
            depthFirstSearch(graph, i, (color + 1) % MAX_COLOR, minColor);
            neighborColor[i] = (neighborColorTemp > *minColor) ? *minColor : neighborColor[i];
        }
    }
}

bool graphColoring(Graph *graph) {
    int color[MAX_VERTICES] = { 0 };
    bool result = true;

    for (int i = 0; i < graph->numVertices; i++) {
        int minColor = MAX_COLOR;
        depthFirstSearch(graph, i, color[i], &minColor);
        if (minColor == MAX_COLOR) {
            printf("Graph cannot be colored with safe colors.\n");
            result = false;
            break;
        }
        color[i] = minColor;
    }

    if (result) {
        printf("Safe graph coloring:\n");
        for (int i = 0; i < graph->numVertices; i++) {
            printf("Vertex %d: Color %d\n", i, color[i]);
        }
    }

    return result;
}

int main() {
    Graph graph;
    initializeGraph(&graph);

    addEdge(&graph, 0, 1);
    addEdge(&graph, 0, 2);
    addEdge(&graph, 1, 2);
    addEdge(&graph, 1, 3);
    addEdge(&graph, 2, 3);
    addEdge(&graph, 2, 4);
    addEdge(&graph, 3, 4);

    graphColoring(&graph);

    return 0;
}