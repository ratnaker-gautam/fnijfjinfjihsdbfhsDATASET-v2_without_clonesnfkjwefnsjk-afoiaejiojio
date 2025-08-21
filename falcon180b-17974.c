//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define N 8
#define INF INT_MAX

int adj_mat[N][N] = {{0, 4, INF, 8}, {INF, 0, 8, INF}, {INF, INF, 0, 2}, {INF, INF, 2, 0}};

void floyd_warshall(int graph[N][N]) {
    int i, j, k;

    for (k = 0; k < N; k++) {
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                if (graph[i][k]!= INF && graph[k][j]!= INF && graph[i][j] > graph[i][k] + graph[k][j]) {
                    graph[i][j] = graph[i][k] + graph[k][j];
                }
            }
        }
    }
}

void print_solution(int dist[], int n) {
    int i;

    printf("Vertex \t Distance from Source\n");
    for (i = 0; i < n; i++) {
        printf("%d \t %d\n", i, dist[i]);
    }
}

int main() {
    int dist[N], prev[N];
    int i, u, v, source;
    clock_t start, end;

    srand(time(NULL));
    source = rand() % N;

    start = clock();
    floyd_warshall(adj_mat);
    end = clock();

    printf("Time taken by Floyd Warshall Algorithm: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    for (i = 0; i < N; i++) {
        dist[i] = adj_mat[source][i];
        prev[i] = -1;
    }

    for (i = 0; i < N - 1; i++) {
        for (u = 0; u < N; u++) {
            for (v = 0; v < N; v++) {
                if (dist[u]!= INF && dist[u] + adj_mat[u][v] < dist[v]) {
                    dist[v] = dist[u] + adj_mat[u][v];
                    prev[v] = u;
                }
            }
        }
    }

    printf("Shortest Path:\n");
    print_solution(dist, N);
    printf("\n");

    return 0;
}