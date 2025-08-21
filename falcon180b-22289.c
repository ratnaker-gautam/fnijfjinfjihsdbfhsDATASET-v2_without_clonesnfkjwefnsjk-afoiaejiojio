//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX
#define V 4
#define E 5

int dist[V][V];
int parent[V][V];
int visited[V][V] = {0};

void dijkstra(int graph[V][V], int start) {
    int u, v, min_dist, i, j;

    for (u = 0; u < V; u++) {
        dist[u][start] = 0;
        parent[u][start] = -1;
    }

    for (i = 1; i < V; i++) {
        for (u = 0; u < V; u++) {
            for (v = 0; v < V; v++) {
                if (graph[u][v] && dist[u][v]!= INF && dist[u][v] + dist[v][i] < dist[u][i]) {
                    dist[u][i] = dist[u][v] + dist[v][i];
                    parent[u][i] = v;
                }
            }
        }
    }
}

void print_solution(int parent[V][V], int start, int end) {
    if (parent[end][start] == -1) {
        printf("No path found.\n");
        return;
    }

    int v = end;
    while (v!= start) {
        printf("%d ", v);
        v = parent[v][start];
    }
    printf("%d\n", start);
}

int main() {
    int graph[V][V] = {
        {0, 2, 3, 1},
        {INF, 0, INF, 2},
        {INF, INF, 0, 1},
        {INF, 2, INF, 0}
    };

    int start = 0;
    int end = 3;

    dijkstra(graph, start);

    print_solution(parent, start, end);

    return 0;
}