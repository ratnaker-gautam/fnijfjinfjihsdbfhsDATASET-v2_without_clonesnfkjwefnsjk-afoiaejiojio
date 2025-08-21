//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_COLORS 7

int graph[MAX_NODES][MAX_NODES];
int colors[MAX_NODES];
int n_nodes;
int n_colors;

int is_valid(int node, int color) {
    for (int i = 0; i < n_nodes; i++) {
        if (graph[node][i] && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

int try_color(int node, int color) {
    if (!is_valid(node, color)) {
        return 0;
    }
    colors[node] = color;
    for (int i = 0; i < n_nodes; i++) {
        if (graph[node][i] &&!colors[i]) {
            if (!try_color(i, color + 1)) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    n_nodes = rand() % MAX_NODES + 1;
    n_colors = rand() % MAX_COLORS + 1;
    printf("Graph with %d nodes and %d colors\n", n_nodes, n_colors);

    for (int i = 0; i < n_nodes; i++) {
        for (int j = i + 1; j < n_nodes; j++) {
            graph[i][j] = rand() % 2;
            graph[j][i] = graph[i][j];
        }
    }

    int success = 0;
    while (!success) {
        for (int i = 0; i < n_nodes; i++) {
            colors[i] = 0;
        }
        success = try_color(0, 1);
    }

    for (int i = 0; i < n_nodes; i++) {
        printf("%d - %d\n", i, colors[i]);
    }

    return 0;
}