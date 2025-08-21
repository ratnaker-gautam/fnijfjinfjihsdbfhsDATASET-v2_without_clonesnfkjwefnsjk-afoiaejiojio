//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX
#define V 4

int graph[V][V];
int dist[V];
int parent[V];

void dijkstra(int src)
{
    int u, v;

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[src] = 0;

    for (int i = 0; i < V - 1; i++) {
        for (int j = 0; j < V; j++) {
            for (int k = 0; k < V; k++) {
                if (graph[j][k]!= INF && dist[j]!= INF && dist[k] > dist[j] + graph[j][k]) {
                    dist[k] = dist[j] + graph[j][k];
                    parent[k] = j;
                }
            }
        }
    }

    printf("Vertex\t Distance from Source\n");

    for (int i = 0; i < V; i++) {
        printf("%d \t %d\n", i, dist[i]);
    }
}

int main()
{
    int graph[V][V] = { { 0, 4, INF, 0 },
                        { INF, 0, 8, 0 },
                        { INF, INF, 0, 2 },
                        { 0, INF, INF, 0 } };

    dijkstra(0);

    return 0;
}