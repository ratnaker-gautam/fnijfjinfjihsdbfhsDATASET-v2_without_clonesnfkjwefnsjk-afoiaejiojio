//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 1000
#define INF 9999

typedef struct {
    int vertex;
    int weight;
} Edge;

typedef struct {
    int vertexCount;
    int edgeCount;
    Edge edges[MAX_VERTICES][MAX_VERTICES];
} Graph;

Graph createGraph(int vertexCount) {
    Graph graph = {.vertexCount = vertexCount};
    for (int i = 0; i < vertexCount; i++) {
        for (int j = i + 1; j < vertexCount; j++) {
            graph.edges[i][j] = (Edge){.vertex = j,.weight = rand() % 100 + 1};
            graph.edges[j][i] = (Edge){.vertex = i,.weight = rand() % 100 + 1};
        }
    }
    return graph;
}

void printGraph(Graph graph) {
    printf("Graph:\n");
    for (int i = 0; i < graph.vertexCount; i++) {
        printf("Vertex %d:\n", i);
        for (int j = 0; j < graph.vertexCount; j++) {
            if (graph.edges[i][j].weight!= INF) {
                printf("  Edge to vertex %d with weight %d\n", j, graph.edges[i][j].weight);
            }
        }
    }
}

int dijkstra(Graph graph, int startVertex) {
    int distances[graph.vertexCount];
    for (int i = 0; i < graph.vertexCount; i++) {
        distances[i] = INF;
    }
    distances[startVertex] = 0;

    int visited[graph.vertexCount];
    for (int i = 0; i < graph.vertexCount; i++) {
        visited[i] = 0;
    }

    int currentVertex = startVertex;
    while (currentVertex!= -1) {
        int minDistance = INF;
        int nextVertex = -1;

        for (int i = 0; i < graph.vertexCount; i++) {
            if (!visited[i] && distances[i] < minDistance) {
                minDistance = distances[i];
                nextVertex = i;
            }
        }

        visited[nextVertex] = 1;
        currentVertex = nextVertex;
    }

    return distances[currentVertex];
}

int main() {
    srand(time(NULL));

    Graph graph = createGraph(10);
    printGraph(graph);

    int startVertex = 0;
    int endVertex = 9;

    int shortestPath = dijkstra(graph, startVertex);

    printf("Shortest path from vertex %d to vertex %d is: %d\n", startVertex, endVertex, shortestPath);

    return 0;
}