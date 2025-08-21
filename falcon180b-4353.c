//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_COLORS 10

typedef struct {
    int node;
    int color;
} NodeColor;

NodeColor graph[MAX_NODES][MAX_COLORS];
int num_nodes, num_colors;

void init_graph() {
    srand(time(NULL));
    num_nodes = rand() % MAX_NODES + 1;
    num_colors = rand() % MAX_COLORS + 1;
    printf("Number of nodes: %d\n", num_nodes);
    printf("Number of colors: %d\n", num_colors);
    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < num_colors; j++) {
            graph[i][j].node = i;
            graph[i][j].color = j;
        }
    }
}

void print_graph() {
    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < num_colors; j++) {
            printf("%d ", graph[i][j].node);
        }
        printf("\n");
    }
}

int is_valid_coloring(int node, int color) {
    for (int i = 0; i < num_nodes; i++) {
        if (graph[i][color].node == node) {
            return 0;
        }
    }
    return 1;
}

void color_node(int node, int color) {
    graph[node][color].node = node;
    graph[node][color].color = color;
}

int main() {
    init_graph();
    printf("Initial graph:\n");
    print_graph();

    int nodes_colored = 0;
    while (nodes_colored < num_nodes) {
        int node = rand() % num_nodes;
        int color = rand() % num_colors;
        if (is_valid_coloring(node, color)) {
            color_node(node, color);
            nodes_colored++;
        }
    }

    printf("\nFinal graph:\n");
    print_graph();
    return 0;
}