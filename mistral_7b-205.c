//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_VERTICES 100
#define TRUE 1
#define FALSE 0

typedef struct {
    int adjMat[MAX_VERTICES][MAX_VERTICES];
    int nVertices;
} Graph;

void printGraph(Graph g) {
    int i, j;
    printf("Adjacency matrix representation of the graph:\n");

    for (i = 0; i < g.nVertices; ++i) {
        printf("\nVertex %d: ", i);
        for (j = 0; j < g.nVertices; ++j)
            printf("%d ", g.adjMat[i][j]);
    }
}

void addEdge(Graph *g, int v1, int v2) {
    g->adjMat[v1][v2] = TRUE;
    g->adjMat[v2][v1] = TRUE;
}

void depthFirstSearch(Graph g, int source, int visited[]) {
    visited[source] = TRUE;
    printf("Visited vertex %d\n", source);

    for (int i = 0; i < g.nVertices; ++i) {
        if (!visited[i] && g.adjMat[source][i] == TRUE) {
            visited[i] = TRUE;
            depthFirstSearch(g, i, visited);
        }
    }
}

bool hasPath(Graph g, int source, int destination) {
    int visited[MAX_VERTICES] = { FALSE };

    depthFirstSearch(g, source, visited);

    return visited[destination];
}

int main(int argc, char const *argv[]) {
    int verticesNumber = 5;

    Graph g;
    g.nVertices = verticesNumber;

    memset(g.adjMat, 0, sizeof(g.adjMat));

    addEdge(&g, 0, 1);
    addEdge(&g, 0, 4);
    addEdge(&g, 1, 2);
    addEdge(&g, 1, 4);
    addEdge(&g, 2, 3);
    addEdge(&g, 3, 4);

    printGraph(g);

    int source = 0, destination = 3;

    if (hasPath(g, source, destination))
        printf("\nThere's a path between vertices %d and %d.\n", source, destination);
    else
        printf("\nThere's no path between vertices %d and %d.\n", source, destination);

    return EXIT_SUCCESS;
}