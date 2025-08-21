//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define NODE 9
#define INF INT_MAX

int dist[NODE][NODE];
int parent[NODE];

void dijkstra(int start) {
    int i, j, u, v;
    for (i = 0; i < NODE; i++) {
        dist[start][i] = 0;
        parent[i] = -1;
    }
    for (i = 0; i < NODE - 1; i++) {
        for (j = 0; j < NODE - 1; j++) {
            if (i!= j) {
                dist[i][j] = rand() % 100;
            }
        }
    }
    dijkstra_util(start, -1);
}

void dijkstra_util(int u, int prev) {
    int i, v;
    int min_dist = INF;
    int min_index;

    for (i = 0; i < NODE; i++) {
        if (dist[u][i] <= min_dist && i!= prev) {
            min_dist = dist[u][i];
            min_index = i;
        }
    }

    for (v = 0; v < NODE; v++) {
        if (v!= u && v!= prev) {
            if (dist[u][v] > dist[u][min_index] + dist[min_index][v]) {
                dist[u][v] = dist[u][min_index] + dist[min_index][v];
                parent[v] = u;
            }
        }
    }
}

int main() {
    int i, j, start, end;

    printf("Enter start node: ");
    scanf("%d", &start);

    printf("Enter end node: ");
    scanf("%d", &end);

    dijkstra(start);

    printf("\nShortest path from node %d to node %d:\n", start, end);
    if (parent[end] == -1) {
        printf("There is no path from %d to %d\n", start, end);
    } else {
        printf("Path: %d ", end);
        while (parent[end]!= -1) {
            end = parent[end];
            printf("%d ", end);
        }
        printf("\nTotal cost: %d\n", dist[start][end]);
    }

    return 0;
}