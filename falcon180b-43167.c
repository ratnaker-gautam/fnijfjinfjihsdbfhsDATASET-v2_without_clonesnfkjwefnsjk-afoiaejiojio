//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define NODES 1000
#define EDGES 2000
#define NODE_RANGE 10000
#define INF INT_MAX

typedef struct {
    int id;
    int x, y;
} Node;

typedef struct {
    int u, v;
    int weight;
} Edge;

Node nodes[NODES];
Edge edges[EDGES];
int dist[NODES];
int parent[NODES];
int n, m;

void init() {
    srand(time(NULL));
    for (int i = 0; i < NODES; i++) {
        nodes[i].id = i;
        nodes[i].x = rand() % NODE_RANGE;
        nodes[i].y = rand() % NODE_RANGE;
    }

    for (int i = 0; i < EDGES; i++) {
        int u = rand() % NODES;
        int v = rand() % NODES;
        while (u == v) {
            u = rand() % NODES;
            v = rand() % NODES;
        }
        edges[i].u = u;
        edges[i].v = v;
        edges[i].weight = rand() % 100;
    }

    n = NODES;
    m = EDGES;
}

void dijkstra(int start) {
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[start] = 0;

    for (int i = 0; i < m; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].weight;

        if (dist[u]!= INF && dist[u] + w < dist[v]) {
            dist[v] = dist[u] + w;
            parent[v] = u;
        }
    }
}

void print_path(int end) {
    if (parent[end] == -1) {
        printf("No path found.\n");
        return;
    }

    printf("Path: %d ", end);
    int v = end;
    while (v!= -1) {
        printf(" -> %d", v);
        v = parent[v];
    }
    printf("\n");
}

int main() {
    init();

    int start, end;
    printf("Enter start node ID: ");
    scanf("%d", &start);
    printf("Enter end node ID: ");
    scanf("%d", &end);

    dijkstra(start);

    print_path(end);

    return 0;
}