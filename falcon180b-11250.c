//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define NODE 100
#define INF INT_MAX

int dist[NODE][NODE];
int parent[NODE][NODE];
int n, m, s, t, u, v, w;

void dijkstra(int graph[NODE][NODE], int src) {
    int i, j, min, u;
    int visited[NODE] = {0};

    for (i = 0; i < n; i++) {
        dist[src][i] = graph[src][i];
        parent[src][i] = -1;
    }

    dist[src][src] = 0;

    for (i = 1; i < n; i++) {
        min = INF;
        u = -1;

        for (j = 0; j < n; j++) {
            if (!visited[j] && dist[src][j] <= min) {
                min = dist[src][j];
                u = j;
            }
        }

        visited[u] = 1;

        for (j = 0; j < n; j++) {
            if (!visited[j] && dist[src][u]!= INF && dist[src][u] + graph[u][j] < dist[src][j]) {
                dist[src][j] = dist[src][u] + graph[u][j];
                parent[src][j] = u;
            }
        }
    }
}

void printSolution(int parent[NODE][NODE], int dest) {
    if (parent[dest][0] == -1) {
        printf("No path found from %d to %d\n", 0, dest);
    } else {
        int i = dest;
        printf("Path from %d to %d: ", 0, dest);
        while (i!= -1) {
            printf("%d ", i);
            i = parent[i][0];
        }
        printf("\n");
    }
}

int main() {
    int graph[NODE][NODE] = {{0, 5, INF, 10},
                             {INF, 0, 3, INF},
                             {INF, INF, 0, 1},
                             {INF, INF, INF, 0}};
    int src, dest;

    printf("Enter the number of nodes: ");
    scanf("%d", &n);

    printf("Enter the source node: ");
    scanf("%d", &src);

    printf("Enter the destination node: ");
    scanf("%d", &dest);

    dijkstra(graph, src);
    printSolution(parent, dest);

    return 0;
}