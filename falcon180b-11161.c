//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define INF 0x3f3f3f3f

typedef struct {
    int u, v;
    int cost;
} Edge;

int n, m;
int dist[MAX_NODES];
int prev[MAX_NODES];
Edge edges[MAX_EDGES];
int adj[MAX_NODES][MAX_NODES];

void init() {
    memset(adj, 0xff, sizeof(adj));
    memset(dist, 0x3f, sizeof(dist));
    memset(prev, -1, sizeof(prev));
}

void add_edge(int u, int v, int cost) {
    edges[m++] = (Edge){u, v, cost};
    adj[u][v] = adj[v][u] = 1;
}

void dijkstra(int start) {
    int i, u, v;
    for (i = 0; i < n; i++) dist[i] = INF;
    dist[start] = 0;

    for (i = 0; i < n - 1; i++) {
        for (u = 0; u < n; u++) {
            for (v = 0; v < n; v++) {
                if (adj[u][v] && dist[u]!= INF && dist[u] + dist[v] < dist[u]) {
                    dist[u] = dist[u] + dist[v];
                    prev[u] = v;
                }
            }
        }
    }
}

int main() {
    int i, u, v, c;
    char line[100];

    scanf("%d%d", &n, &m);
    init();

    for (i = 0; i < m; i++) {
        scanf("%d%d%d", &u, &v, &c);
        add_edge(u, v, c);
    }

    dijkstra(0);

    printf("Vertex\t Distance from Source\n");
    for (i = 0; i < n; i++) {
        printf("%d \t %d\n", i, dist[i]);
    }

    return 0;
}