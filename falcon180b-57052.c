//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_V 100
#define MAX_E 200
#define MAX_C 7

int V, E, C;
int graph[MAX_V][MAX_V];
int color[MAX_V];
int parent[MAX_V];

void init() {
    for (int i = 0; i < MAX_V; i++) {
        color[i] = -1;
        parent[i] = -1;
    }
}

void readGraph() {
    printf("Enter number of vertices: ");
    scanf("%d", &V);
    printf("Enter number of edges: ");
    scanf("%d", &E);

    for (int i = 0; i < E; i++) {
        int u, v;
        printf("Enter edge %d (u, v): ", i + 1);
        scanf("%d %d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1;
    }
}

void dfs(int u) {
    color[u] = 0;

    for (int v = 0; v < V; v++) {
        if (graph[u][v] == 1 && color[v] == -1) {
            parent[v] = u;
            dfs(v);
        }
    }
}

void backtrack(int u) {
    printf("%d ", u);
    if (parent[u]!= -1) {
        backtrack(parent[u]);
    }
}

int main() {
    srand(time(0));
    init();
    readGraph();

    printf("Enter number of colors: ");
    scanf("%d", &C);

    if (C < 1 || C > MAX_C) {
        printf("Invalid number of colors\n");
        return 0;
    }

    if (E > (V - 1) * C) {
        printf("Graph cannot be colored with %d colors\n", C);
        return 0;
    }

    dfs(0);

    printf("\n");
    backtrack(0);

    return 0;
}