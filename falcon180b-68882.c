//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NODES 20
#define EDGES 40
#define INF 9999

typedef struct {
    int u, v, w;
} Edge;

Edge edges[EDGES];
int dist[NODES];
int prev[NODES];

void init() {
    int i;
    for (i = 0; i < NODES; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
}

void bellmanFord(int start) {
    int i, j, u, v;
    for (i = 1; i <= NODES - 1; i++) {
        for (j = 0; j < EDGES; j++) {
            u = edges[j].u;
            v = edges[j].v;
            if (dist[u]!= INF && dist[u] + edges[j].w < dist[v]) {
                dist[v] = dist[u] + edges[j].w;
                prev[v] = u;
            }
        }
    }
}

void printSolution(int end) {
    int v = end;
    while (v!= -1) {
        printf("%d ", v);
        v = prev[v];
    }
}

int main() {
    int i, u, v, w;
    srand(time(NULL));

    for (i = 0; i < EDGES; i++) {
        u = rand() % NODES;
        v = rand() % NODES;
        while (u == v) {
            v = rand() % NODES;
        }
        w = rand() % 100;
        edges[i].u = u;
        edges[i].v = v;
        edges[i].w = w;
    }

    init();
    bellmanFord(0);

    int end = rand() % NODES;
    while (end == 0) {
        end = rand() % NODES;
    }

    printf("Shortest path from node 0 to node %d:\n", end);
    printSolution(end);

    return 0;
}