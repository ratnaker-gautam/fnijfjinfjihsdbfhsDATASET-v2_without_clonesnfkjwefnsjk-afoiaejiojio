//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100
#define MAX_EDGES 200
#define INF 1000000

typedef struct {
    int id;
    char name[20];
} Vertex;

typedef struct {
    int from, to;
    int weight;
} Edge;

Vertex graph[MAX_VERTICES];
Edge edges[MAX_EDGES];
int numVertices, numEdges;

void addVertex(char* name) {
    numVertices++;
    strcpy(graph[numVertices-1].name, name);
}

void addEdge(int from, int to, int weight) {
    numEdges++;
    edges[numEdges-1].from = from;
    edges[numEdges-1].to = to;
    edges[numEdges-1].weight = weight;
}

void dijkstra(int start) {
    int i, j, k;
    int dist[MAX_VERTICES];
    int visited[MAX_VERTICES];
    int prev[MAX_VERTICES];

    for (i = 0; i < numVertices; i++) {
        dist[i] = INF;
        visited[i] = 0;
        prev[i] = -1;
    }

    dist[start] = 0;

    for (i = 0; i < numVertices - 1; i++) {
        int minDist = INF;
        int u = -1;

        for (j = 0; j < numVertices; j++) {
            if (!visited[j] && dist[j] < minDist) {
                minDist = dist[j];
                u = j;
            }
        }

        visited[u] = 1;

        for (k = 0; k < numEdges; k++) {
            if (edges[k].from == u &&!visited[edges[k].to]) {
                int newDist = dist[u] + edges[k].weight;

                if (newDist < dist[edges[k].to]) {
                    dist[edges[k].to] = newDist;
                    prev[edges[k].to] = u;
                }
            }
        }
    }

    for (i = 0; i < numVertices; i++) {
        printf("%s -> %d\n", graph[i].name, dist[i]);
    }
}

int main() {
    int i;

    addVertex("A");
    addVertex("B");
    addVertex("C");
    addVertex("D");
    addVertex("E");

    addEdge(0, 1, 10);
    addEdge(0, 2, 5);
    addEdge(1, 2, 1);
    addEdge(2, 3, 2);
    addEdge(3, 4, 8);

    dijkstra(0);

    return 0;
}