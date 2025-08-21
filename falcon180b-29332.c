//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 5
#define E 10

int graph[V][V];
int visited[V];

void add_edge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void dfs(int v, int visited[], int time) {
    visited[v] = 1;
    printf("%d ", v);
    time++;
    int i;
    for (i = 0; i < V; i++) {
        if (graph[v][i] == 1 && visited[i] == 0) {
            dfs(i, visited, time);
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
    add_edge(0, 1);
    add_edge(0, 2);
    add_edge(1, 2);
    add_edge(2, 0);
    add_edge(2, 3);
    add_edge(3, 3);

    int visited[V];
    for (i = 0; i < V; i++) {
        visited[i] = 0;
    }

    int time = 0;
    dfs(2, visited, time);

    return 0;
}