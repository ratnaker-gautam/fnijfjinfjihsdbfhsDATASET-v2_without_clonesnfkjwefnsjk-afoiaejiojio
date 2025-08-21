//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTEX 100
#define MAX_EDGE 200
#define INF 9999

typedef struct {
    int start;
    int end;
    int weight;
} Edge;

typedef struct {
    int vertex;
    int distance;
} Vertex;

void createGraph(int numVertices, Edge edges[]) {
    for (int i = 0; i < numVertices; i++) {
        edges[i].start = i;
        edges[i].end = -1;
        edges[i].weight = INF;
    }
}

void addEdge(Edge edges[], int numVertices, int start, int end, int weight) {
    edges[start].end = end;
    edges[start].weight = weight;
    edges[end].end = start;
    edges[end].weight = weight;
}

void dijkstra(int numVertices, Edge edges[], int start, Vertex distances[]) {
    int visited[numVertices];
    memset(visited, 0, sizeof(visited));
    distances[start].distance = 0;
    for (int i = 0; i < numVertices - 1; i++) {
        int minDistance = INF;
        int u = -1;
        for (int j = 0; j < numVertices; j++) {
            if (visited[j] == 0 && distances[j].distance < minDistance) {
                minDistance = distances[j].distance;
                u = j;
            }
        }
        visited[u] = 1;
        for (int v = 0; v < numVertices; v++) {
            if (edges[u].end == v &&!visited[v]) {
                int newDistance = distances[u].distance + edges[u].weight;
                if (newDistance < distances[v].distance) {
                    distances[v].distance = newDistance;
                }
            }
        }
    }
}

int main() {
    int numVertices, numEdges;
    scanf("%d %d", &numVertices, &numEdges);

    Edge edges[MAX_EDGE];
    createGraph(numVertices, edges);

    int start, end, weight;
    for (int i = 0; i < numEdges; i++) {
        scanf("%d %d %d", &start, &end, &weight);
        addEdge(edges, numVertices, start, end, weight);
    }

    int source;
    scanf("%d", &source);

    Vertex distances[numVertices];
    dijkstra(numVertices, edges, source, distances);

    printf("Vertex\tDistance\n");
    for (int i = 0; i < numVertices; i++) {
        printf("%d\t\t%d\n", i, distances[i].distance);
    }

    return 0;
}