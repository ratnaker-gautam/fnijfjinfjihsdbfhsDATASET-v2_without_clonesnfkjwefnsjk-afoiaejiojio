//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 10
#define MAX_EDGES 20

typedef struct Vertex {
    int index;
    struct Vertex* neighbors;
} Vertex;

void createGraph(Vertex** graph, int numVertices, int numEdges) {
    *graph = (Vertex*)malloc(sizeof(Vertex) * numVertices);
    for (int i = 0; i < numVertices; i++) {
        (*graph)[i].index = i;
        (*graph)[i].neighbors = NULL;
    }

    for (int i = 0; i < numEdges; i++) {
        int u = rand() % numVertices;
        int v = rand() % numVertices;
        addEdge(graph, u, v);
    }
}

void addEdge(Vertex** graph, int u, int v) {
    Vertex* neighbor = (Vertex*)malloc(sizeof(Vertex));
    neighbor->index = v;
    neighbor->neighbors = NULL;

    graph[u]->neighbors = neighbor;
}

void mapTopology(Vertex** graph) {
    for (int i = 0; i < MAX_VERTICES; i++) {
        Vertex* vertex = graph[i];
        printf("Vertex %d: ", vertex->index);
        for (Vertex* neighbor = vertex->neighbors; neighbor; neighbor = neighbor->neighbors) {
            printf("Neighbor %d ", neighbor->index);
        }
        printf("\n");
    }
}

int main() {
    Vertex** graph;
    createGraph(&graph, 5, 10);
    mapTopology(graph);

    return 0;
}