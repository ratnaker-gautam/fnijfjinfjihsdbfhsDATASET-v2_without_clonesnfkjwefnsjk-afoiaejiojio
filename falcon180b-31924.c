//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_COLORS 10

typedef struct {
    int node;
    int color;
} GraphNode;

GraphNode graph[MAX_NODES];
int n_nodes;
int n_colors;

void init_graph(int size, int colors) {
    n_nodes = size;
    n_colors = colors;
    for (int i = 0; i < n_nodes; i++) {
        graph[i].node = i;
        graph[i].color = -1;
    }
}

void print_graph() {
    for (int i = 0; i < n_nodes; i++) {
        printf("%d - %d\n", i, graph[i].color);
    }
}

int is_valid(int node, int color) {
    for (int i = 0; i < n_nodes; i++) {
        if (graph[i].node == node && graph[i].color == color) {
            return 0;
        }
    }
    return 1;
}

int color_graph() {
    int colors[MAX_COLORS];
    for (int i = 0; i < n_colors; i++) {
        colors[i] = -1;
    }
    int nodes_colored = 0;
    int current_color = 0;

    while (nodes_colored < n_nodes) {
        int found = 0;
        for (int i = 0; i < n_nodes; i++) {
            if (graph[i].color == -1 && is_valid(i, current_color)) {
                graph[i].color = current_color;
                colors[current_color] = i;
                found = 1;
                nodes_colored++;
            }
        }
        if (!found) {
            current_color++;
        }
    }

    printf("Colored graph:\n");
    for (int i = 0; i < n_nodes; i++) {
        printf("%d - %d\n", i, graph[i].color);
    }

    return 0;
}

int main() {
    srand(time(NULL));
    int size = rand() % MAX_NODES + 1;
    int colors = rand() % MAX_COLORS + 2;

    init_graph(size, colors);
    color_graph();
    print_graph();

    return 0;
}