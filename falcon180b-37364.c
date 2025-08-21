//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000
#define MAX_COLOR 1000

int graph[MAX_NODES][MAX_NODES];
int nnodes, nedges;
int colors[MAX_NODES];
int num_colors;

void init_graph() {
    memset(graph, 0, sizeof(graph));
    nnodes = 0;
    nedges = 0;
    num_colors = 0;
}

void add_edge(int u, int v) {
    graph[u][v] = graph[v][u] = 1;
    nedges++;
}

void add_node() {
    nnodes++;
    for (int i = 0; i < nnodes; i++) {
        graph[i][nnodes - 1] = graph[nnodes - 1][i] = 1;
    }
}

void color_graph() {
    int *color = calloc(nnodes, sizeof(int));
    for (int i = 0; i < nnodes; i++) {
        int c = 0;
        while (colors[c] == i) {
            c++;
        }
        color[i] = c;
        colors[c] = i;
        num_colors++;
    }
    for (int i = 0; i < nnodes; i++) {
        for (int j = i + 1; j < nnodes; j++) {
            if (graph[i][j] == 1) {
                int k = color[i] + color[j];
                if (k >= num_colors) {
                    num_colors = k + 1;
                }
            }
        }
    }
    printf("Number of colors: %d\n", num_colors);
}

int main() {
    init_graph();
    add_node();
    add_edge(0, 1);
    add_edge(1, 2);
    add_edge(2, 0);
    add_edge(0, 2);
    add_edge(1, 0);
    color_graph();
    return 0;
}