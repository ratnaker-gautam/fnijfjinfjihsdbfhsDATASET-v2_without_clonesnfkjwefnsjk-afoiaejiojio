//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define MAX_EDGES 2000
#define INF 999999

int graph[MAX_NODES][MAX_NODES];
int dist[MAX_NODES];
int n, m;

void init_graph() {
    memset(graph, INF, sizeof(graph));
    memset(dist, 0, sizeof(dist));
}

void add_edge(int u, int v, int w) {
    graph[u][v] = w;
}

void dijkstra(int start) {
    int i, j, u, v;
    for (i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[start] = 0;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n; j++) {
            for (u = 0; u < n; u++) {
                for (v = 0; v < n; v++) {
                    if (graph[u][v] > graph[u][j] + graph[j][v]) {
                        graph[u][v] = graph[u][j] + graph[j][v];
                    }
                }
            }
        }
        for (u = 0; u < n; u++) {
            for (v = 0; v < n; v++) {
                if (graph[u][v]!= INF && dist[u] + graph[u][v] < dist[v]) {
                    dist[v] = dist[u] + graph[u][v];
                }
            }
        }
    }
}

int main() {
    int i, j, u, v, w;
    scanf("%d %d", &n, &m);
    init_graph();
    for (i = 0; i < m; i++) {
        scanf("%d %d %d", &u, &v, &w);
        add_edge(u, v, w);
    }
    dijkstra(0);
    for (i = 0; i < n; i++) {
        printf("%d ", dist[i]);
    }
    return 0;
}