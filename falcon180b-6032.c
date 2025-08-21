//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define N 10
#define INF 9999

int dist[N][N];
int parent[N][N];

void initDist() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (i == j) {
                dist[i][j] = 0;
            } else {
                dist[i][j] = INF;
            }
        }
    }
}

void initParent() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            parent[i][j] = -1;
        }
    }
}

void dijkstra(int start) {
    int i, j, u, v;
    int minDist = INF, index;

    for (i = 0; i < N; i++) {
        dist[start][i] = 0;
        parent[start][i] = start;
    }

    for (i = 1; i < N; i++) {
        for (j = 0; j < N; j++) {
            for (u = 0; u < N; u++) {
                for (v = 0; v < N; v++) {
                    if (dist[u][v]!= INF && dist[u][v] + dist[u][j] < dist[v][j]) {
                        dist[v][j] = dist[u][v] + dist[u][j];
                        parent[v][j] = u;
                    }
                }
            }
        }
    }
}

int main() {
    int i, j, k, start, end;

    initDist();
    initParent();

    printf("Enter the start node: ");
    scanf("%d", &start);

    printf("Enter the end node: ");
    scanf("%d", &end);

    dijkstra(start);

    printf("The shortest distance from node %d to node %d is: %d\n", start, end, dist[start][end]);

    return 0;
}