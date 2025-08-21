//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define NODE 10
#define INF 9999

int dist[NODE][NODE];

void floyd_warshall(int graph[NODE][NODE]) {
    int i, j, k;
    for (k = 0; k < NODE; k++) {
        for (i = 0; i < NODE; i++) {
            for (j = 0; j < NODE; j++) {
                if (graph[i][k]!= INF && graph[k][j]!= INF && graph[i][j] > graph[i][k] + graph[k][j]) {
                    graph[i][j] = graph[i][k] + graph[k][j];
                }
            }
        }
    }
}

void print_solution(int dist[NODE][NODE], int n) {
    int i, j;
    printf("\n\nShortest Distance Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", dist[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int graph[NODE][NODE] = {{0, 4, INF, 0},
                            {INF, 0, 2, INF},
                            {INF, INF, 0, 1},
                            {INF, INF, INF, 0}};
    int dist[NODE][NODE];

    floyd_warshall(graph);

    for (int i = 0; i < NODE; i++) {
        for (int j = 0; j < NODE; j++) {
            dist[i][j] = graph[i][j];
        }
    }

    print_solution(dist, NODE);

    return 0;
}