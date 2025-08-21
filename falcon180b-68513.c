//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 5

int graph[V][V];

void add_edge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void dfs_util(int v, bool visited[]) {
    visited[v] = true;
    printf("%d ", v);
    for (int i = 0; i < V; i++) {
        if (graph[v][i] == 1 &&!visited[i]) {
            dfs_util(i, visited);
        }
    }
}

void dfs(int v) {
    bool visited[V];
    for (int i = 0; i < V; i++) {
        visited[i] = false;
    }
    dfs_util(v, visited);
}

void bfs_util(int v, bool visited[]) {
    visited[v] = true;
    printf("%d ", v);
    for (int i = 0; i < V; i++) {
        if (graph[v][i] == 1 &&!visited[i]) {
            bfs_util(i, visited);
        }
    }
}

void bfs(int v) {
    bool visited[V];
    for (int i = 0; i < V; i++) {
        visited[i] = false;
    }
    bfs_util(v, visited);
}

int main() {
    int graph[V][V] = { { 0, 1, 0, 0, 0 },
                        { 1, 0, 1, 0, 1 },
                        { 0, 1, 0, 1, 0 },
                        { 0, 0, 1, 0, 1 },
                        { 0, 1, 0, 1, 0 } };

    printf("Depth First Search: ");
    dfs(0);
    printf("\n\n");

    printf("Breadth First Search: ");
    bfs(0);
    printf("\n\n");

    return 0;
}