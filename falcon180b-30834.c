//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define NODES 100
#define EDGES 200
#define INF INT_MAX

int graph[NODES][NODES];
int dist[NODES];
int parent[NODES];

void init_graph() {
    int i, j;
    for (i = 0; i < NODES; i++) {
        for (j = 0; j < NODES; j++) {
            graph[i][j] = rand() % 100;
        }
    }
}

void dijkstra(int start) {
    int i, u, v;
    dist[start] = 0;
    for (i = 0; i < NODES; i++) {
        parent[i] = -1;
    }
    for (i = 0; i < NODES - 1; i++) {
        for (u = 0; u < NODES; u++) {
            for (v = 0; v < NODES; v++) {
                if (graph[u][v]!= INF && dist[u]!= INF && dist[u] + graph[u][v] < dist[v]) {
                    dist[v] = dist[u] + graph[u][v];
                    parent[v] = u;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_graph();
    int start, end;
    printf("Enter start node: ");
    scanf("%d", &start);
    printf("Enter end node: ");
    scanf("%d", &end);
    dijkstra(start);
    printf("Shortest path from %d to %d:\n", start, end);
    int v = end;
    while (v!= -1) {
        printf("%d ", v);
        v = parent[v];
    }
    printf("\nTotal weight: %d\n", dist[end]);
    return 0;
}