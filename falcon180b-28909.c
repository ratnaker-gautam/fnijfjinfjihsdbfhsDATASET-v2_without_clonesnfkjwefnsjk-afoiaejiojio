//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_NODES 100
#define INF INT_MAX

typedef struct {
    int x;
    int y;
} Node;

Node graph[MAX_NODES];
int n;

void init() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        graph[i].x = -1;
        graph[i].y = -1;
    }
    n = 0;
}

void add_node(int x, int y) {
    if (n >= MAX_NODES) {
        printf("Error: Maximum number of nodes exceeded!\n");
        exit(1);
    }
    graph[n].x = x;
    graph[n].y = y;
    n++;
}

void add_edge(int u, int v, int cost) {
    graph[u].x = v;
    graph[u].y = cost;
    graph[v].x = u;
    graph[v].y = cost;
}

void dijkstra(int start) {
    int i, u, v;
    int dist[MAX_NODES];
    int visited[MAX_NODES];

    for (i = 0; i < MAX_NODES; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[start] = 0;

    for (i = 0; i < n - 1; i++) {
        for (u = 0; u < MAX_NODES; u++) {
            if (dist[u]!= INF && graph[u].x!= -1) {
                v = graph[u].x;
                if (dist[u] + graph[u].y < dist[v]) {
                    dist[v] = dist[u] + graph[u].y;
                }
            }
        }
    }

    printf("Vertex\tDistance from Source\n");
    for (i = 0; i < MAX_NODES; i++) {
        if (dist[i]!= INF)
            printf("%d\t\t%d\n", i, dist[i]);
    }
}

int main() {
    int i, j, cost;

    init();

    add_node(0, 0);
    add_node(1, 1);
    add_node(2, 2);
    add_node(3, 3);
    add_node(4, 4);

    add_edge(0, 1, 4);
    add_edge(0, 2, 8);
    add_edge(1, 2, 8);
    add_edge(1, 3, 2);
    add_edge(2, 3, 1);
    add_edge(2, 4, 2);
    add_edge(3, 4, 1);

    dijkstra(0);

    return 0;
}