//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTEX 1000
#define MAX_EDGE 5000
#define INF 0x3f3f3f3f

typedef struct edge {
    int to, cost;
} Edge;

int n, m, start, end;
Edge graph[MAX_EDGE];
int dist[MAX_VERTEX];
int prev[MAX_VERTEX];

void init() {
    memset(graph, 0, sizeof(graph));
    memset(dist, INF, sizeof(dist));
    memset(prev, -1, sizeof(prev));
}

void add_edge(int u, int v, int c) {
    graph[m++] = (Edge) {v, c};
    graph[m++] = (Edge) {u, c};
}

int spfa(int s) {
    int i, u, v;
    for (i = 0; i < n; ++i)
        dist[i] = INF;

    dist[s] = 0;
    int count = 0;

    for (i = 0; i < n - 1; ++i) {
        for (u = 0; u < n; ++u) {
            for (v = 0; v < n; ++v) {
                if (dist[u]!= INF && dist[u] + graph[u * n + v].cost < dist[v]) {
                    dist[v] = dist[u] + graph[u * n + v].cost;
                    prev[v] = u;
                }
            }
        }
    }

    for (i = 0; i < n; ++i) {
        if (dist[i] == INF)
            return -1;
    }

    return 0;
}

int main() {
    int i, u, v, c;
    scanf("%d%d%d%d", &n, &m, &start, &end);

    init();

    for (i = 0; i < m; ++i) {
        scanf("%d%d%d", &u, &v, &c);
        add_edge(u, v, c);
        add_edge(v, u, c);
    }

    int ans = spfa(start);

    if (ans == -1) {
        printf("-1\n");
    } else {
        printf("%d\n", dist[end]);
    }

    return 0;
}