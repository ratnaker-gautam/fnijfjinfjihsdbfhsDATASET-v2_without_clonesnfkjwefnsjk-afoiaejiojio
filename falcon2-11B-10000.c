//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR 3
#define MAX_NODES 10

void print_graph(int graph[MAX_NODES][MAX_NODES], int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < num_nodes; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

int graph_color(int graph[MAX_NODES][MAX_NODES], int num_nodes, int color[MAX_COLOR]) {
    int colors[MAX_COLOR] = {0};
    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < num_nodes; j++) {
            if (graph[i][j] == 1) {
                if (colors[color[i]] == 0) {
                    colors[color[i]]++;
                } else {
                    return 0;
                }
            }
        }
    }
    return 1;
}

int main() {
    int graph[MAX_NODES][MAX_NODES] = {{1, 1, 0, 0, 0, 0},
                                    {0, 1, 1, 1, 0, 0},
                                    {0, 0, 1, 1, 1, 0},
                                    {0, 0, 1, 0, 0, 0},
                                    {0, 0, 0, 0, 1, 0},
                                    {0, 0, 0, 0, 0, 1}};
    int color[MAX_COLOR] = {0};
    int num_nodes = 6;
    if (graph_color(graph, num_nodes, color)) {
        printf("Graph Coloring Success\n");
        print_graph(graph, num_nodes);
        printf("Colors used: ");
        for (int i = 0; i < MAX_COLOR; i++) {
            if (color[i] > 0) {
                printf("%d ", i);
            }
        }
        printf("\n");
    } else {
        printf("Graph Coloring Failed\n");
    }
    return 0;
}