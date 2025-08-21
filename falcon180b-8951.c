//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_N 1000
#define MAX_M 1000000

int n, m;
int graph[MAX_N][MAX_N];
int color[MAX_N];

void init_graph() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = 0;
        }
    }
}

void add_edge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void backtrack(int u, int c) {
    color[u] = c;
    for (int v = 0; v < n; v++) {
        if (graph[u][v] && color[v] == -1) {
            int k = 1;
            while (color[k] == -1) {
                k++;
            }
            color[v] = k;
            backtrack(v, k);
        } else if (graph[u][v] && color[v]!= c && color[v]!= -1) {
            printf("Error: Graph is not a tree\n");
            exit(1);
        }
    }
}

int main() {
    srand(time(NULL));
    n = rand() % MAX_N + 1;
    m = rand() % MAX_M + 1;
    printf("Number of vertices: %d\n", n);
    printf("Number of edges: %d\n", m);

    for (int i = 0; i < n; i++) {
        color[i] = -1;
    }

    init_graph();

    for (int i = 0; i < m; i++) {
        int u = rand() % n;
        int v = rand() % n;
        while (graph[u][v] || graph[v][u]) {
            u = rand() % n;
            v = rand() % n;
        }
        add_edge(u, v);
    }

    int k = 1;
    while (k <= n) {
        backtrack(0, k);
        k++;
    }

    printf("Vertex\tColor\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\n", i, color[i]);
    }

    return 0;
}