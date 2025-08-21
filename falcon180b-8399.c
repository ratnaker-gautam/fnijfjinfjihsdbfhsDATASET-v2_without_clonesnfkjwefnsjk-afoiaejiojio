//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define V 9
#define E 8

int graph[V][V];
int parent[V];
int visited[V];
int path[V];

void findPath(int v);
void printPath(int v);

int main() {
    int i, j, u, v;

    printf("Enter the graph as an adjacency matrix:\n");
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    int start = 0;
    printf("Enter the starting vertex: ");
    scanf("%d", &start);

    dfs(start);

    return 0;
}

void dfs(int v) {
    visited[v] = true;
    printf("%d ", v);

    for (int u = 0; u < V; u++) {
        if (graph[v][u] == 1 &&!visited[u]) {
            parent[u] = v;
            dfs(u);
        }
    }
}

void findPath(int v) {
    if (v == 0) {
        printf("\nPath: ");
        for (int i = 0; i < V; i++) {
            printf("%d ", path[i]);
        }
        printf("\n");
        return;
    }

    findPath(parent[v]);
    path[v] = v;
}

void printPath(int v) {
    if (v == 0) {
        printf("\nPath: ");
        for (int i = 0; i < V; i++) {
            printf("%d ", path[i]);
        }
        printf("\n");
        return;
    }

    printPath(parent[v]);
    path[v] = v;
}