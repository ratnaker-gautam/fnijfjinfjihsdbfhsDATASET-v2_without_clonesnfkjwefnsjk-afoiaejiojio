//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 1000
#define MAX_COLOR 1000

typedef struct {
    int vertex;
    int color;
} GraphVertex;

GraphVertex graph[MAX_VERTICES];
int numVertices;
int numColors;
int colorMap[MAX_COLOR];
int numUsedColors;

void init() {
    numVertices = 0;
    numColors = 0;
    numUsedColors = 0;
}

void addVertex(int vertex) {
    graph[numVertices].vertex = vertex;
    graph[numVertices].color = -1;
    numVertices++;
}

void addEdge(int vertex1, int vertex2) {
    graph[vertex1].color = -1;
    graph[vertex2].color = -1;
}

bool isValid(int color) {
    for (int i = 0; i < numVertices; i++) {
        if (graph[i].color == color) {
            return false;
        }
    }
    return true;
}

void colorGraph(int startColor) {
    colorMap[0] = startColor;
    numUsedColors = 1;

    for (int i = 0; i < numVertices; i++) {
        if (graph[i].color == -1) {
            int newColor = -1;

            for (int j = 0; j < numUsedColors; j++) {
                if (isValid(colorMap[j] + 1)) {
                    newColor = colorMap[j] + 1;
                    break;
                }
            }

            if (newColor == -1) {
                numColors++;
                colorMap[numColors - 1] = i;
                graph[i].color = numColors - 1;
            } else {
                graph[i].color = newColor;
            }
        }
    }
}

void printGraph() {
    for (int i = 0; i < numVertices; i++) {
        printf("%d: %d\n", graph[i].vertex, graph[i].color);
    }
}

int main() {
    init();

    addVertex(1);
    addVertex(2);
    addVertex(3);
    addVertex(4);
    addVertex(5);

    addEdge(1, 2);
    addEdge(2, 3);
    addEdge(3, 4);
    addEdge(4, 5);
    addEdge(5, 1);

    colorGraph(0);
    printGraph();

    return 0;
}