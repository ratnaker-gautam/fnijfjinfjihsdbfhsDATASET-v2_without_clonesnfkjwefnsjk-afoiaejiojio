//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100
#define MAX_EDGES 500
#define INF 999999

typedef struct {
    int start;
    int end;
    int weight;
} Edge;

typedef struct {
    int vertexCount;
    int edgeCount;
    Edge edges[MAX_EDGES];
} Graph;

void initGraph(Graph *g, int vertices) {
    g->vertexCount = vertices;
    g->edgeCount = 0;
}

void addEdge(Graph *g, int start, int end, int weight) {
    if (g->edgeCount < MAX_EDGES) {
        g->edges[g->edgeCount].start = start;
        g->edges[g->edgeCount].end = end;
        g->edges[g->edgeCount].weight = weight;
        g->edgeCount++;
    } else {
        printf("Cannot add more edges!\n");
    }
}

void printGraph(Graph *g) {
    printf("Graph representation (edges):\n");
    for (int i = 0; i < g->edgeCount; i++) {
        printf("Edge %d: %d -> %d (Weight: %d)\n",
               i + 1, g->edges[i].start, g->edges[i].end, g->edges[i].weight);
    }
}

void dijkstra(Graph *g, int source) {
    int dist[MAX_VERTICES];
    int visited[MAX_VERTICES] = {0};

    for (int i = 0; i < g->vertexCount; i++) {
        dist[i] = INF;
    }
    dist[source] = 0;

    for (int i = 0; i < g->vertexCount - 1; i++) {
        int minIndex = -1;
        for (int j = 0; j < g->vertexCount; j++) {
            if (!visited[j] && (minIndex == -1 || dist[j] < dist[minIndex])) {
                minIndex = j;
            }
        }
        visited[minIndex] = 1;

        for (int j = 0; j < g->edgeCount; j++) {
            if (g->edges[j].start == minIndex && 
                !visited[g->edges[j].end] && 
                dist[minIndex] != INF &&
                dist[minIndex] + g->edges[j].weight < dist[g->edges[j].end]) {
                dist[g->edges[j].end] = dist[minIndex] + g->edges[j].weight;
            }
        }
    }
    printf("Shortest distances from source %d:\n", source);
    for (int i = 0; i < g->vertexCount; i++) {
        printf("Distance to %d: %d\n", i, dist[i]);
    }
}

int main() {
    Graph g;
    initGraph(&g, 6);

    addEdge(&g, 0, 1, 7);
    addEdge(&g, 0, 2, 9);
    addEdge(&g, 0, 5, 14);
    addEdge(&g, 1, 2, 10);
    addEdge(&g, 1, 3, 15);
    addEdge(&g, 2, 3, 11);
    addEdge(&g, 2, 5, 2);
    addEdge(&g, 3, 4, 6);
    addEdge(&g, 4, 5, 9);

    printGraph(&g);
    
    dijkstra(&g, 0);

    return 0;
}