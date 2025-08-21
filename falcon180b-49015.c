//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define MAX 100
#define INF INT_MAX

int dist[MAX][MAX];
int parent[MAX][MAX];

void init() {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            dist[i][j] = INF;
            parent[i][j] = -1;
        }
    }
}

void dijkstra(int start) {
    int u, v, min_dist;
    int visited[MAX] = {0};

    visited[start] = 1;
    dist[start][start] = 0;

    for (int i = 0; i < MAX - 1; i++) {
        min_dist = INF;
        u = -1;

        for (int j = 0; j < MAX; j++) {
            if (!visited[j] && dist[start][j] < min_dist) {
                min_dist = dist[start][j];
                u = j;
            }
        }

        visited[u] = 1;

        for (int j = 0; j < MAX; j++) {
            if (!visited[j]) {
                v = dist[start][u] + dist[u][j];

                if (v < dist[start][j]) {
                    dist[start][j] = v;
                    parent[start][j] = u;
                }
            }
        }
    }
}

void print_solution(int end) {
    int v = end;

    while (v!= -1) {
        printf("%d ", v);
        v = parent[end][v];
    }
}

int main() {
    int start, end;

    srand(time(NULL));
    init();

    printf("Enter the start node: ");
    scanf("%d", &start);

    printf("Enter the end node: ");
    scanf("%d", &end);

    dijkstra(start);
    print_solution(end);

    return 0;
}