//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

#define INF INT_MAX
#define V 4

int graph[V][V];
int dist[V];
int parent[V];

void dijkstra(int src)
{
    int u, v, i, j, k, min_dist;

    for (i = 0; i < V; i++)
        dist[i] = INF, parent[i] = -1;

    dist[src] = 0;

    for (k = 0; k < V - 1; k++) {
        for (i = 0; i < V; i++) {
            for (j = 0; j < V; j++) {
                if (graph[i][j] && dist[i]!= INF && dist[i] + graph[i][j] < dist[j])
                    dist[j] = dist[i] + graph[i][j], parent[j] = i;
            }
        }
    }

    printf("Vertex\t Distance\tPath\n");
    for (i = 0; i < V; i++) {
        printf("%d \t\t %d \t\t", i, dist[i]);
        if (parent[i] == -1)
            printf("No Path\n");
        else
            printf("-> %d\n", parent[i]);
    }
}

int main()
{
    int graph[V][V] = {{0, 5, 1, 0},
                     {5, 0, 5, 1},
                     {1, 5, 0, 2},
                     {0, 1, 2, 0}};

    dijkstra(0);

    return 0;
}