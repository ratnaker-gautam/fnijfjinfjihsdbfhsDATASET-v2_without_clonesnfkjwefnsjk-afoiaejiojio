//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NODES 1000
#define MAX_EDGES 5000
#define INF 1000000

typedef struct {
    int u, v, w;
} Edge;

Edge edges[MAX_EDGES];
int n, m, start, end, i, j, k, u, v, w;
int dist[MAX_NODES];
int parent[MAX_NODES];

void init() {
    srand(time(NULL));
    for (i = 0; i < MAX_EDGES; i++) {
        edges[i].u = rand() % MAX_NODES;
        edges[i].v = rand() % MAX_NODES;
        edges[i].w = rand() % 100 + 1;
    }

    scanf("%d %d", &n, &m);
    start = rand() % n;
    end = rand() % n;

    for (i = 0; i < m; i++) {
        scanf("%d %d %d", &u, &v, &w);
        edges[i].u = u;
        edges[i].v = v;
        edges[i].w = w;
    }
}

void dijkstra(int s) {
    int i, u;

    for (i = 0; i < n; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[s] = 0;

    for (i = 0; i < n - 1; i++) {
        u = -1;
        for (j = 0; j < n; j++) {
            if (dist[j] < INF && (u == -1 || dist[j] < dist[u]))
                u = j;
        }

        for (j = 0; j < n; j++) {
            if (dist[j] > dist[u] + edges[k].w) {
                dist[j] = dist[u] + edges[k].w;
                parent[j] = u;
            }
        }
    }
}

int main() {
    init();
    dijkstra(start);

    printf("Vertex\t Distance from Source\n");
    for (i = 0; i < n; i++)
        printf("%d \t %d\n", i, dist[i]);

    return 0;
}