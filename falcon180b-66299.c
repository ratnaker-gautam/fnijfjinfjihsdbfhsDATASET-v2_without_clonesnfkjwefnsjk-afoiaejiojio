//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX_V 100
#define MAX_E 1000
#define MAX_COLOR 7

int V, E;
int graph[MAX_V][MAX_V];
int color[MAX_V];

void init_graph(int v, int e) {
    V = v;
    E = e;
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }
}

void add_edge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

int is_safe(int v, int c) {
    for (int u = 0; u < V; u++) {
        if (graph[v][u] && color[u] == c) {
            return 0;
        }
    }
    return 1;
}

void color_graph() {
    int i, j;
    for (i = 0; i < V; i++) {
        color[i] = 0;
    }
    for (i = 0; i < V; i++) {
        for (j = 0; j < MAX_COLOR; j++) {
            if (is_safe(i, j)) {
                color[i] = j;
                break;
            }
        }
    }
}

void print_graph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j]) {
                printf("%d ", color[i]);
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

int main() {
    init_graph(6, 9);
    add_edge(0, 1);
    add_edge(0, 2);
    add_edge(0, 3);
    add_edge(1, 2);
    add_edge(1, 3);
    add_edge(2, 4);
    add_edge(2, 5);
    add_edge(3, 4);
    add_edge(3, 5);
    add_edge(4, 5);
    color_graph();
    print_graph();
    return 0;
}