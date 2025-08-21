//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_VERTICES 10
#define MAX_NAME_LENGTH 50

typedef struct Vertex {
    char name[MAX_NAME_LENGTH];
    bool visited;
} Vertex;

typedef struct Graph {
    Vertex vertices[MAX_VERTICES];
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    int vertexCount;
} Graph;

void initializeGraph(Graph *g) {
    g->vertexCount = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adjacencyMatrix[i][j] = 0;
        }
    }
}

void addVertex(Graph *g, const char *name) {
    if (g->vertexCount < MAX_VERTICES) {
        strncpy(g->vertices[g->vertexCount].name, name, MAX_NAME_LENGTH);
        g->vertices[g->vertexCount].visited = false;
        g->vertexCount++;
    } else {
        printf("Graph is full, cannot add vertex %s\n", name);
    }
}

void addEdge(Graph *g, const char *from, const char *to) {
    int i, j;
    for (i = 0; i < g->vertexCount; i++) {
        if (strcmp(g->vertices[i].name, from) == 0)
            break;
    }
    for (j = 0; j < g->vertexCount; j++) {
        if (strcmp(g->vertices[j].name, to) == 0)
            break;
    }
    if (i < g->vertexCount && j < g->vertexCount) {
        g->adjacencyMatrix[i][j] = 1; // directed edge from `from` to `to`
        g->adjacencyMatrix[j][i] = 1; // undirected edge as well
    } else {
        printf("Edge could not be added, one of the vertices does not exist.\n");
    }
}

void printGraph(Graph *g) {
    printf("Graph adjacency matrix:\n");
    for (int i = 0; i < g->vertexCount; i++) {
        for (int j = 0; j < g->vertexCount; j++) {
            printf("%d ", g->adjacencyMatrix[i][j]);
        }
        printf("\n");
    }
}

void DFS(Graph *g, int vertexIndex) {
    g->vertices[vertexIndex].visited = true;
    printf("Visited: %s\n", g->vertices[vertexIndex].name);
    for (int j = 0; j < g->vertexCount; j++) {
        if (g->adjacencyMatrix[vertexIndex][j] == 1 && !g->vertices[j].visited) {
            DFS(g, j);
        }
    }
}

void depthFirstSearch(Graph *g, const char *startVertex) {
    int startIndex = -1;
    for (int i = 0; i < g->vertexCount; i++) {
        if (strcmp(g->vertices[i].name, startVertex) == 0) {
            startIndex = i;
            break;
        }
    }
    if (startIndex != -1) {
        DFS(g, startIndex);
    } else {
        printf("Start vertex not found: %s\n", startVertex);
    }
}

int main() {
    Graph g;
    initializeGraph(&g);

    printf("Adding vertices...\n");
    addVertex(&g, "A");
    addVertex(&g, "B");
    addVertex(&g, "C");
    addVertex(&g, "D");
    addVertex(&g, "E");

    printf("Adding edges...\n");
    addEdge(&g, "A", "B");
    addEdge(&g, "A", "C");
    addEdge(&g, "B", "D");
    addEdge(&g, "C", "E");
    addEdge(&g, "E", "D");

    printGraph(&g);

    printf("Performing Depth First Search starting from vertex A:\n");
    depthFirstSearch(&g, "A");

    return 0;
}