//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_VERTEX 1000
#define MAX_EDGE 10000

typedef struct {
    int vertex1;
    int vertex2;
    double weight;
} Edge;

int vertexCount = 0;
int edgeCount = 0;
Edge edges[MAX_EDGE];
int distances[MAX_VERTEX];
int previous[MAX_VERTEX];

void bellmanFord(int startVertex) {
    int i, j;
    for (i = 0; i < vertexCount; i++) {
        distances[i] = INFINITY;
        previous[i] = -1;
    }
    distances[startVertex] = 0;
    for (i = 1; i < vertexCount; i++) {
        for (j = 0; j < edgeCount; j++) {
            if (distances[edges[j].vertex1]!= INFINITY && distances[edges[j].vertex1] + edges[j].weight < distances[edges[j].vertex2]) {
                distances[edges[j].vertex2] = distances[edges[j].vertex1] + edges[j].weight;
                previous[edges[j].vertex2] = edges[j].vertex1;
            }
        }
    }
    for (i = 0; i < edgeCount; i++) {
        if (distances[edges[i].vertex1]!= INFINITY && distances[edges[i].vertex1] + edges[i].weight < distances[edges[i].vertex2]) {
            printf("Negative weight cycle detected\n");
            exit(1);
        }
    }
}

int main() {
    int i, j;
    int startVertex = 0;
    int endVertex = 1;
    vertexCount = 2;
    edgeCount = 1;
    edges[0].vertex1 = startVertex;
    edges[0].vertex2 = endVertex;
    edges[0].weight = 3.5;
    bellmanFord(startVertex);
    printf("Distance from %d to %d: %.2f\n", startVertex, endVertex, distances[endVertex]);
    return 0;
}