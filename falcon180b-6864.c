//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define V 9
#define INF INT_MAX

int graph[V][V];

void dijkstra(int src) {
    int dist[V];
    int visited[V];
    int u, v;

    for (u = 0; u < V; u++) {
        dist[u] = INF;
        visited[u] = 0;
    }

    dist[src] = 0;

    for (int i = 0; i < V - 1; i++) {
        for (u = 0; u < V; u++) {
            for (v = 0; v < V; v++) {
                if (dist[u]!= INF && dist[u] + graph[u][v] < dist[v]) {
                    dist[v] = dist[u] + graph[u][v];
                }
            }
        }
    }

    printf("Vertex\t Distance from Source\n");
    for (u = 0; u < V; u++) {
        printf("%d \t %d\n", u, dist[u]);
    }
}

int main() {
    int graph[V][V] = { { 0, 4, INF, 0, 0, 0, INF, INF, 8 },
                        { INF, 0, 8, INF, 0, 0, INF, 7, 11 },
                        { INF, 3, 0, INF, 9, 14, 0, INF, 2 },
                        { 0, INF, INF, 0, 0, 9, 10, 0, 0 },
                        { 0, 0, 5, INF, 0, 13, 1, 6, 0 },
                        { INF, 0, 1, 7, 0, 4, 8, 0, 0 },
                        { INF, 0, INF, 9, 1, INF, 0, 2, 0 },
                        { INF, 7, 0, INF, 5, 0, 3, 0, 1 },
                        { 0, INF, 2, 0, INF, 8, 0, 1, 0 } };

    int source;
    srand(time(NULL));
    source = rand() % V;

    dijkstra(source);

    return 0;
}