//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100
#define MAX_COLORS 10

int graph[MAX_NODES][MAX_NODES];
int colors[MAX_NODES];
int num_nodes, num_colors;

int is_safe(int node, int color) {
    for (int i = 0; i < num_nodes; i++) {
        if (graph[node][i] && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

int color_graph(int node) {
    if (node == num_nodes) {
        return 1;
    }

    for (int i = 0; i < num_colors; i++) {
        if (is_safe(node, i)) {
            colors[node] = i;
            if (color_graph(node + 1)) {
                return 1;
            }
            colors[node] = -1;
        }
    }
    return 0;
}

int main() {
    // Initialize the graph
    num_nodes = 5;
    num_colors = 3;

    graph[0][1] = 1;
    graph[0][2] = 1;
    graph[0][3] = 1;
    graph[1][2] = 1;
    graph[1][3] = 1;
    graph[2][3] = 1;
    graph[2][4] = 1;
    graph[3][4] = 1;

    // Initialize the colors
    for (int i = 0; i < num_nodes; i++) {
        colors[i] = -1;
    }

    // Color the graph
    if (color_graph(0)) {
        // Print the colors
        printf("Colors: ");
        for (int i = 0; i < num_nodes; i++) {
            printf("%d ", colors[i]);
        }
        printf("\n");
    } else {
        printf("No solution\n");
    }

    return 0;
}