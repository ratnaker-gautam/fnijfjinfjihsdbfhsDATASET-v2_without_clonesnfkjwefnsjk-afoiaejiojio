//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define V 9
#define INF INT_MAX

int dist[V][V];

void floyd_warshall(int graph[V][V]) {
    int i, j, k;

    for (k = 0; k < V; k++) {
        for (i = 0; i < V; i++) {
            for (j = 0; j < V; j++) {
                if (graph[i][k]!= INF && graph[k][j]!= INF && graph[i][j] > graph[i][k] + graph[k][j]) {
                    graph[i][j] = graph[i][k] + graph[k][j];
                }
            }
        }
    }
}

void print_solution(int dist[V][V], int n) {
    int i, j;

    printf("Shortest distances between every pair of vertices:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", dist[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int graph[V][V] = {{0, 4, INF, INF, INF}, {INF, 0, 1, INF, 2}, {INF, INF, 0, INF, INF}, {INF, INF, INF, 0, INF}, {INF, 2, INF, INF, 0}};
    int dist[V][V];

    floyd_warshall(graph);

    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            dist[i][j] = graph[i][j];
        }
    }

    print_solution(dist, V);

    return 0;
}