//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define V 9
#define INF INT_MAX

int dist[V][V];
int parent[V][V];

void floyd_warshall(int graph[V][V]) {
    int i, j, k;

    for (k = 0; k < V; k++) {
        for (i = 0; i < V; i++) {
            for (j = 0; j < V; j++) {
                if (graph[i][k]!= INF && graph[k][j]!= INF && dist[i][j] > graph[i][k] + graph[k][j]) {
                    dist[i][j] = graph[i][k] + graph[k][j];
                    parent[i][j] = k;
                }
            }
        }
    }
}

void print_solution(int n, int dist[][V], int parent[][V]) {
    int i, j;

    printf("Vertex\t Distance\tPath\n");
    for (i = 0; i < n; i++) {
        printf("%d \t %d \t", i, dist[i][i]);
        for (j = 0; j < n; j++) {
            if (dist[i][j]!= INF && j!= i) {
                printf("%d ", j);
            }
        }
        printf("\n");
    }
}

int main() {
    int graph[V][V] = { { 0, 4, INF, 0 },
                        { INF, 0, 8, 0 },
                        { INF, INF, 0, 2 },
                        { 0, INF, INF, 0 },
                        { INF, 5, INF, 1 },
                        { INF, INF, 3, INF },
                        { INF, INF, INF, 6 },
                        { INF, INF, INF, INF },
                        { 1, INF, INF, INF } };

    floyd_warshall(graph);

    printf("Shortest distance between every pair of vertices:\n");
    print_solution(V, dist, parent);

    return 0;
}