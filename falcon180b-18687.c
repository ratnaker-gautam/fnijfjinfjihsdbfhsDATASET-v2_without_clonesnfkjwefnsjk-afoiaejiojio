//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000
#define MAX_COLOR 6
#define INF INT_MAX

typedef struct {
    int u;
    int v;
    int w;
} Edge;

Edge graph[MAX_EDGES];
int n, m;

int color[MAX_NODES];
int visited[MAX_NODES];
int parent[MAX_NODES];
int node_count[MAX_COLOR];

void init_graph() {
    for (int i = 0; i < MAX_EDGES; i++) {
        graph[i].u = -1;
        graph[i].v = -1;
        graph[i].w = 0;
    }
}

void add_edge(int u, int v, int w) {
    graph[m].u = u;
    graph[m].v = v;
    graph[m].w = w;
    m++;
}

void init_color() {
    for (int i = 0; i < n; i++) {
        color[i] = -1;
    }
}

void init_visited() {
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }
}

void init_parent() {
    for (int i = 0; i < n; i++) {
        parent[i] = -1;
    }
}

void init_node_count() {
    for (int i = 0; i < MAX_COLOR; i++) {
        node_count[i] = 0;
    }
}

void dfs(int u, int c) {
    visited[u] = 1;
    color[u] = c;
    node_count[c]++;
    for (int i = 0; i < n; i++) {
        if (graph[u].v == i &&!visited[i]) {
            parent[i] = u;
            dfs(i, c);
        }
    }
}

void solve() {
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfs(i, color[i] + 1);
            color[i] = color[i] + 1;
        }
    }
}

int main() {
    srand(time(0));
    n = rand() % MAX_NODES + 1;
    m = rand() % MAX_EDGES + 1;
    init_graph();
    for (int i = 0; i < m; i++) {
        int u = rand() % n;
        int v = rand() % n;
        int w = rand() % MAX_COLOR;
        add_edge(u, v, w);
    }
    init_color();
    init_visited();
    init_parent();
    init_node_count();
    solve();
    printf("Color: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", color[i]);
    }
    printf("\n");
    return 0;
}