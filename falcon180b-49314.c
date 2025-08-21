//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 1000
#define MAX_EDGES 2000

typedef struct {
    int vertex;
    int weight;
} Edge;

typedef struct {
    int numVertices;
    int numEdges;
    Edge edges[MAX_EDGES];
} Graph;

Graph createGraph(int numVertices) {
    Graph g = {.numVertices = numVertices,.numEdges = 0};
    return g;
}

void addEdge(Graph* g, int from, int to, int weight) {
    Edge e = {.vertex = to,.weight = weight};
    g->edges[g->numEdges++] = e;
}

void printGraph(Graph g) {
    printf("Graph has %d vertices and %d edges:\n", g.numVertices, g.numEdges);
    for (int i = 0; i < g.numEdges; i++) {
        printf("Edge from %d to %d with weight %d\n", g.edges[i].vertex, i, g.edges[i].weight);
    }
}

int main() {
    srand(time(NULL));

    int numVertices, numEdges;
    printf("Enter number of vertices: ");
    scanf("%d", &numVertices);

    Graph g = createGraph(numVertices);

    printf("Enter number of edges: ");
    scanf("%d", &numEdges);

    for (int i = 0; i < numEdges; i++) {
        int from, to;
        printf("Enter vertices for edge %d: ", i);
        scanf("%d %d", &from, &to);
        addEdge(&g, from, to, rand() % 100);
    }

    printGraph(g);

    return 0;
}