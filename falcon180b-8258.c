//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 9
#define E 10

int graph[V][V];

void addEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void printGraph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j]) {
                printf("%d ", j);
            }
        }
        printf("\n");
    }
}

void dfs(int v, bool visited[]) {
    visited[v] = true;
    printf("%d ", v);
    int i;
    for (i = 0; i < V; i++) {
        if (graph[v][i] == 1 &&!visited[i]) {
            dfs(i, visited);
        }
    }
}

int main() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 2);
    addEdge(2, 0);
    addEdge(2, 3);
    addEdge(2, 4);
    addEdge(3, 4);
    addEdge(3, 5);
    addEdge(4, 5);
    addEdge(5, 6);
    addEdge(6, 7);
    addEdge(7, 8);
    addEdge(8, 6);
    addEdge(8, 7);
    addEdge(6, 8);

    printf("The graph is:\n");
    printGraph();

    bool visited[V];
    for (i = 0; i < V; i++) {
        visited[i] = false;
    }
    printf("\nDFS traversal starting from vertex 2:\n");
    dfs(2, visited);

    return 0;
}