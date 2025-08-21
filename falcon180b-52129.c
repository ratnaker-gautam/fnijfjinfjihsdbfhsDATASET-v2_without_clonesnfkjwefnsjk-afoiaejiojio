//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX
#define V 4
#define E 6

int graph[V][V];
int dist[V];
int parent[V];

void dijkstra(int src) {
    int u, v, min_dist, i;

    for (i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[src] = 0;

    for (i = 0; i < V - 1; i++) {
        for (u = 0; u < V; u++) {
            for (v = 0; v < V; v++) {
                if (graph[u][v]!= INF && dist[u]!= INF && dist[u] + graph[u][v] < dist[v]) {
                    dist[v] = dist[u] + graph[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    printf("Vertex\t Distance from Source\n");
    for (i = 0; i < V; i++) {
        printf("%d \t %d\n", i, dist[i]);
    }

    printf("\nPath: ");
    if (parent[3] == -1)
        printf("No path found\n");
    else
        printf("%d ", 3);

    while (parent[3]!= -1) {
        printf("%d ", parent[3]);
        u = parent[3];
        v = 3;
        if (u == v)
            break;
    }

    printf("\n");
}

int main() {
    int graph[V][V] = {{0, 2, INF, 1}, {INF, 0, 3, INF}, {INF, INF, 0, 1}, {INF, INF, INF, 0}};

    dijkstra(0);

    return 0;
}