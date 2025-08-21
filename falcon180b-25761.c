//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define V 9
#define INF INT_MAX

int min_color[V];
int graph[V][V];

void init() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }
}

void add_edge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void print_graph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j] == 1) {
                printf("%d ", j);
            }
        }
        printf("\n");
    }
}

void color(int v, int c) {
    min_color[v] = c;
    int i;
    for (i = 0; i < V; i++) {
        if (graph[v][i] == 1 && min_color[i] == -1) {
            color(i, c + 1);
        }
    }
}

int main() {
    init();
    add_edge(0, 1);
    add_edge(0, 2);
    add_edge(0, 3);
    add_edge(0, 4);
    add_edge(1, 2);
    add_edge(1, 3);
    add_edge(1, 4);
    add_edge(2, 3);
    add_edge(2, 4);
    add_edge(3, 4);
    int i;
    for (i = 0; i < V; i++) {
        if (min_color[i] == -1) {
            color(i, 1);
        }
    }
    printf("Vertex\tColor\n");
    for (i = 0; i < V; i++) {
        printf("%d\t%d\n", i, min_color[i]);
    }
    return 0;
}