//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define MAX_VERTICES 100
#define MIN_COLOR 0
#define MAX_COLOR 6

typedef struct Edge {
    int src, dest;
} Edge;

typedef struct Graph {
    int numVertices;
    int** adjMat;
} Graph;

Graph* createGraph(int numVertices) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->numVertices = numVertices;
    graph->adjMat = (int**)calloc(numVertices, sizeof(int*));

    for (int i = 0; i < numVertices; ++i) {
        graph->adjMat[i] = (int*)calloc(numVertices, sizeof(int));
    }

    return graph;
}

void addEdge(Graph* graph, int src, int dest) {
    graph->adjMat[src][dest] = 1;
    graph->adjMat[dest][src] = 1;
}

bool isSafe(Graph* graph, int vertex, int color) {
    for (int i = 0; i < graph->numVertices; ++i) {
        if (i != vertex && graph->adjMat[i][vertex] && graph->adjMat[vertex][i] && graph->adjMat[i][vertex] == graph->adjMat[vertex][i] && abs(color - graph->adjMat[vertex][i]) <= 1) {
            return false;
        }
    }

    return true;
}

int graphColoring(Graph* graph, int numColors) {
    int* color = (int*)calloc(graph->numVertices, sizeof(int));
    int numColorsUsed = 0;

    for (int vertex = 0; vertex < graph->numVertices; ++vertex) {
        if (!color[vertex]) {
            for (int colorIndex = 0; colorIndex < numColors; ++colorIndex) {
                if (isSafe(graph, vertex, colorIndex)) {
                    color[vertex] = colorIndex;
                    numColorsUsed++;
                    break;
                }
            }
        }
    }

    free(color);
    return numColorsUsed;
}

void printGraph(Graph* graph) {
    for (int i = 0; i < graph->numVertices; ++i) {
        for (int j = 0; j < graph->numVertices; ++j) {
            printf("%d ", graph->adjMat[i][j]);
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));

    Graph* graph = createGraph(10);

    for (int i = 0; i < 15; ++i) {
        int src = rand() % 10;
        int dest = rand() % 10;

        addEdge(graph, src, dest);
    }

    printf("Graph Matrix Representation:\n");
    printGraph(graph);

    int numColors = 6;
    int numColorsUsed = graphColoring(graph, numColors);

    printf("Number of Colors Used: %d\n", numColorsUsed);

    freeGraph(graph);

    return 0;
}

void freeGraph(Graph* graph) {
    for (int i = 0; i < graph->numVertices; ++i) {
        free(graph->adjMat[i]);
    }

    free(graph->adjMat);
    free(graph);
}