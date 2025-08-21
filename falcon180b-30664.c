//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000
#define INF 9999999

typedef struct {
    int u, v, w;
} Edge;

Edge edges[MAX_EDGES];
int adj[MAX_NODES][MAX_NODES];
int n, m;

void init() {
    n = rand() % MAX_NODES + 1;
    m = rand() % MAX_EDGES + 1;
    for (int i = 0; i < m; i++) {
        int u = rand() % n;
        int v = rand() % n;
        int w = rand() % 1000 + 1;
        edges[i] = (Edge) {u, v, w};
    }
}

void kruskal() {
    int count = 0;
    int parent[n];
    for (int i = 0; i < n; i++) {
        parent[i] = i;
    }

    for (int i = 0; i < m; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;

        int rootU = findParent(parent, u);
        int rootV = findParent(parent, v);

        if (rootU!= rootV) {
            adj[rootU][rootV] = w;
            adj[rootV][rootU] = w;
            count++;
        }
    }

    printf("Minimum Spanning Tree: \n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (adj[i][j]!= INF) {
                printf("%d - %d (%d)\n", i, j, adj[i][j]);
            }
        }
    }

    printf("Total weight: %d\n", count);
}

int findParent(int parent[], int i) {
    if (parent[i] == i) {
        return i;
    } else {
        return parent[i] = findParent(parent, parent[i]);
    }
}

int main() {
    srand(time(NULL));
    init();
    kruskal();
    return 0;
}