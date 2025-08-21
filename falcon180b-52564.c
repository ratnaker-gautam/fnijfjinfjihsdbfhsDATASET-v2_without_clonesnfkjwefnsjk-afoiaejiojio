//Falcon-180B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX

#define MAX_V 20
#define MAX_E 30

typedef struct {
    int v, w;
} Edge;

typedef struct {
    int dist, prev;
} Vertex;

void dijkstra(int graph[MAX_V][MAX_V], int start, int end) {
    int n = 0;
    int V[MAX_V];
    int dist[MAX_V];
    int prev[MAX_V];
    int u, v, w;

    for (int i = 0; i < MAX_V; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }

    V[n++] = start;
    dist[start] = 0;

    while (n > 0) {
        u = V[--n];

        for (int i = 0; i < MAX_V; i++) {
            if (graph[u][i]!= INF && dist[i] > dist[u] + graph[u][i]) {
                dist[i] = dist[u] + graph[u][i];
                prev[i] = u;
            }
        }
    }

    printf("Shortest path from %d to %d:\n", start, end);
    int path = end;

    while (path!= -1) {
        printf("%d ", path);
        path = prev[path];
    }

    printf("\n");
}

int main() {
    int graph[MAX_V][MAX_V] = {
        {0, 5, INF, INF},
        {INF, 0, 3, 1},
        {INF, INF, 0, 2},
        {INF, INF, INF, 0}
    };

    dijkstra(graph, 0, 3);

    return 0;
}