//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_COLORS 10

int graph[MAX_NODES][MAX_NODES] = { 0 };
int colors[MAX_NODES] = { 0 };
int n_nodes;
int n_colors;

void initialize_graph(int n) {
    n_nodes = n;
    n_colors = 1;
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

int color_graph(int start_node) {
    int i, j;
    int color = 0;
    colors[start_node] = color;
    for (i = 0; i < n_nodes; i++) {
        if (graph[start_node][i] == 1 && colors[i] == 0) {
            colors[i] = color;
            color++;
        }
    }
    for (i = 0; i < n_nodes; i++) {
        for (j = 0; j < n_nodes; j++) {
            if (graph[i][j] == 1 && colors[i] == colors[j]) {
                return 0;
            }
        }
    }
    return 1;
}

int main(int argc, char *argv[]) {
    int i, j;
    int start_node;
    srand(time(NULL));
    n_nodes = rand() % MAX_NODES + 1;
    n_colors = rand() % MAX_COLORS + 1;
    initialize_graph(n_nodes);
    for (i = 0; i < n_nodes; i++) {
        for (j = 0; j < n_nodes; j++) {
            add_edge(i, j);
        }
    }
    start_node = rand() % n_nodes;
    int result = color_graph(start_node);
    if (result == 1) {
        for (i = 0; i < n_nodes; i++) {
            printf("%d: %d\n", i, colors[i]);
        }
    } else {
        printf("Invalid input graph!\n");
    }
    return 0;
}