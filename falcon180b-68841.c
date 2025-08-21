//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_VERTEX 100
#define MAX_EDGE 200
#define INF 99999

typedef struct {
    int id;
    char name[20];
} Vertex;

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

Vertex vertices[MAX_VERTEX];
Edge edges[MAX_EDGE];

int numVertices, numEdges;

void addVertex(char *name) {
    numVertices++;
    strcpy(vertices[numVertices-1].name, name);
}

void addEdge(int from, int to, int weight) {
    numEdges++;
    edges[numEdges-1].from = from;
    edges[numEdges-1].to = to;
    edges[numEdges-1].weight = weight;
}

void bellmanFord(int start) {
    int i, j, k;
    int distance[MAX_VERTEX];
    int parent[MAX_VERTEX];

    for (i = 0; i < numVertices; i++) {
        distance[i] = INF;
        parent[i] = -1;
    }

    distance[start] = 0;

    for (i = 1; i < numVertices - 1; i++) {
        for (j = 0; j < numEdges; j++) {
            if (distance[edges[j].from] + edges[j].weight < distance[edges[j].to]) {
                distance[edges[j].to] = distance[edges[j].from] + edges[j].weight;
                parent[edges[j].to] = edges[j].from;
            }
        }
    }

    for (i = 0; i < numEdges; i++) {
        if (distance[edges[i].to] + edges[i].weight < distance[edges[i].from]) {
            printf("Negative cycle detected!\n");
            exit(0);
        }
    }

    printf("Vertex\tDistance\tPath\n");
    for (i = 0; i < numVertices; i++) {
        printf("%s\t\t%d\t\t", vertices[i].name, distance[i]);
        k = i;
        while (k!= -1) {
            printf("%s ", vertices[parent[k]].name);
            k = parent[k];
        }
        printf("\n");
    }
}

int main() {
    int i, j, k;

    addVertex("A");
    addVertex("B");
    addVertex("C");
    addVertex("D");

    addEdge(0, 1, 3);
    addEdge(0, 2, 4);
    addEdge(1, 2, 2);
    addEdge(2, 3, 1);

    bellmanFord(0);

    return 0;
}