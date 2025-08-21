//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: curious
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
    int i, j, u, min_dist = 0;
    int count = 0;

    for (i = 0; i < V; i++)
        dist[i] = INF, parent[i] = -1;

    dist[src] = 0;

    for (count = 0; count < V - 1; count++) {
        min_dist = INF;
        u = -1;

        for (i = 0; i < V; i++) {
            if (dist[i] <= min_dist && parent[i] == -1) {
                min_dist = dist[i];
                u = i;
            }
        }

        dist[u] = INF;

        for (i = 0; i < V; i++) {
            if ((graph[u][i] && dist[u]!= INF && dist[u] + graph[u][i] < dist[i]) ||
                (graph[u][i] == 0 && dist[u]!= INF && dist[i] == INF)) {
                dist[i] = dist[u] + graph[u][i];
                parent[i] = u;
            }
        }
    }
}

void printSolution(int dist[], int n)
{
    printf("Vertex    Distance from Source\n");
    for (int i = 0; i < V; i++)
        printf("%d \t\t %d\n", i, dist[i]);
}

int main()
{
    int graph[V][V] = { { 0, 2, 0, 6 },
                        { 2, 0, 3, 8 },
                        { 0, 3, 0, 2 },
                        { 6, 8, 2, 0 } };

    int src = 0;

    dijkstra(src);

    printf("The shortest distances from node %d are:\n", src);
    printSolution(dist, V);

    return 0;
}