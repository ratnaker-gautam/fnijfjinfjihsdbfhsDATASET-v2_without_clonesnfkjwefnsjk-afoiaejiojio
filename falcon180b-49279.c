//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100
#define MAX_COLORS 10

typedef struct {
    int id;
    char color;
} Vertex;

typedef struct {
    Vertex vertices[MAX_VERTICES];
    int numVertices;
} Graph;

void initializeGraph(Graph *graph) {
    graph->numVertices = 0;
}

void addVertex(Graph *graph, int id, char color) {
    if (graph->numVertices == MAX_VERTICES) {
        printf("Error: Graph is full\n");
        return;
    }
    graph->vertices[graph->numVertices].id = id;
    graph->vertices[graph->numVertices].color = color;
    graph->numVertices++;
}

void addEdge(Graph *graph, int from, int to) {
    if (from >= MAX_VERTICES || to >= MAX_VERTICES || from < 0 || to < 0) {
        printf("Error: Invalid vertex IDs\n");
        return;
    }
    Vertex *fromVertex = &graph->vertices[from];
    Vertex *toVertex = &graph->vertices[to];
    if (fromVertex->color == toVertex->color) {
        printf("Error: Vertices have the same color\n");
        return;
    }
}

bool isGraphColored(Graph *graph) {
    for (int i = 0; i < graph->numVertices; i++) {
        for (int j = i + 1; j < graph->numVertices; j++) {
            if (graph->vertices[i].color == graph->vertices[j].color) {
                return false;
            }
        }
    }
    return true;
}

void printGraph(Graph *graph) {
    for (int i = 0; i < graph->numVertices; i++) {
        printf("%d (%c)\n", graph->vertices[i].id, graph->vertices[i].color);
    }
}

int main() {
    Graph graph;
    initializeGraph(&graph);
    addVertex(&graph, 1, 'A');
    addVertex(&graph, 2, 'B');
    addVertex(&graph, 3, 'C');
    addVertex(&graph, 4, 'D');
    addVertex(&graph, 5, 'E');
    addEdge(&graph, 1, 2);
    addEdge(&graph, 2, 3);
    addEdge(&graph, 3, 4);
    addEdge(&graph, 4, 5);
    if (isGraphColored(&graph)) {
        printf("Graph is colored!\n");
    } else {
        printf("Graph is not colored.\n");
    }
    printGraph(&graph);
    return 0;
}