//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define INF INT_MAX
#define V 9
#define E 17

int dist[V][V];
int parent[V][V];
int adj_matrix[V][V] = {
    {0, 2, 0, 0, 0, 0, 0, 0, 0},
    {2, 0, 3, 0, 0, 0, 0, 0, 0},
    {0, 3, 0, 1, 0, 0, 0, 0, 0},
    {0, 0, 1, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0},
    {0, 0, 0, 0, 1, 0, 2, 0, 0},
    {0, 0, 0, 0, 0, 2, 0, 1, 0},
    {0, 0, 0, 0, 0, 0, 1, 0, 2},
    {0, 0, 0, 0, 0, 0, 0, 2, 0}
};

void dijkstra(int start) {
    int u, v, i, j;
    int min_dist = 0, min_u = -1;

    for (i = 0; i < V; i++) {
        dist[start][i] = adj_matrix[start][i];
        parent[start][i] = -1;
    }

    dist[start][start] = 0;

    for (i = 1; i < V; i++) {
        min_dist = INF;
        min_u = -1;

        for (u = 0; u < V; u++) {
            if (dist[start][u]!= INF && dist[start][u] + dist[u][i] < min_dist) {
                min_dist = dist[start][u] + dist[u][i];
                min_u = u;
            }
        }

        for (v = 0; v < V; v++) {
            if (dist[start][v]!= INF && dist[start][v] + dist[min_u][v] < dist[start][v]) {
                dist[start][v] = dist[start][min_u] + dist[min_u][v];
                parent[start][v] = min_u;
            }
        }
    }
}

int main() {
    int start = 0, end = 8;

    dijkstra(start);

    printf("Vertex\t Distance from Source\n");
    for (int i = 0; i < V; i++) {
        printf("%d \t %d\n", i, dist[start][i]);
    }

    printf("\nPath: ");
    int v = end;
    while (v!= -1) {
        printf("%d ", v);
        v = parent[start][v];
    }

    return 0;
}