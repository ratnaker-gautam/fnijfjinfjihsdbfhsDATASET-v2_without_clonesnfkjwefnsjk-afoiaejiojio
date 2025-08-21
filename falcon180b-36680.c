//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define V 6

int graph[V][V];
int color[V];

void init_graph() {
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

bool is_safe(int v, int c, int color[V]) {
    int i;
    for (i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return false;
        }
    }
    return true;
}

void color_graph(int start) {
    int i, j, c;
    for (i = 0; i < V; i++) {
        color[i] = -1;
    }
    color[start] = 0;
    for (i = 1; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j] && color[j]!= -1) {
                c = color[j] + 1;
                if (is_safe(i, c, color)) {
                    color[i] = c;
                    break;
                }
            }
        }
    }
}

void print_colors(int color[V]) {
    int i;
    for (i = 0; i < V; i++) {
        printf("%d ", color[i]);
    }
    printf("\n");
}

int main() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (i!= j) {
                add_edge(i, j);
            }
        }
    }
    init_graph();
    color_graph(0);
    print_colors(color);
    return 0;
}