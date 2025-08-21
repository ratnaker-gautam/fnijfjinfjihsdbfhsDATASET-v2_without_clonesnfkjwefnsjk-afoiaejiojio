//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_V 100
#define MAX_E 500

typedef struct {
    int v;
    int w;
} Edge;

typedef struct {
    int v;
    int color;
    int parent;
} Vertex;

Edge graph[MAX_E];
Vertex adj[MAX_V];
int n, m, k;

void init() {
    n = rand() % MAX_V + 1;
    m = rand() % MAX_E + 1;
    k = rand() % (n + 1) + 1;
    printf("Graph: %d vertices, %d edges\n", n, m);
    printf("K colors\n");
    for (int i = 0; i < m; i++) {
        graph[i].v = rand() % n;
        graph[i].w = rand() % n;
        if (graph[i].v!= graph[i].w) {
            printf("%d - %d\n", graph[i].v, graph[i].w);
        }
    }
}

void dfs(int u, int c) {
    adj[u].color = c;
    for (int v = 0; v < n; v++) {
        if (graph[adj[u].v * n + v].v == u && adj[v].color == -1) {
            adj[v].parent = u;
            dfs(v, c);
        }
    }
}

void color(int u, int c) {
    if (adj[u].color!= -1) {
        return;
    }
    adj[u].color = c;
    for (int v = 0; v < n; v++) {
        if (graph[adj[u].v * n + v].v == u && adj[v].color == -1) {
            color(v, c);
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    for (int i = 0; i < n; i++) {
        adj[i].color = -1;
        adj[i].parent = -1;
    }
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (adj[i].color == -1) {
            count++;
            dfs(i, count);
        }
    }
    printf("Minimum number of colors: %d\n", count);
    return 0;
}