//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 1000

int colors[MAX_NODES];
int count_colors[MAX_NODES];
int color_count;

int dfs(int node, int parent) {
    int color = 0;
    int i;

    colors[node] = color;
    count_colors[color]++;
    for(i = 0; i < MAX_NODES; i++) {
        if(colors[i] == 0 && i!= parent) {
            if(dfs(i, node) == -1)
                return -1;
        }
    }
    return color;
}

void graph_coloring(int graph[MAX_NODES][MAX_NODES], int num_nodes) {
    color_count = 0;

    for(int i = 0; i < num_nodes; i++) {
        if(colors[i] == 0)
            color_count++;
    }

    for(int i = 0; i < num_nodes; i++) {
        if(colors[i] == 0) {
            int color = dfs(i, -1);
            if(color == -1) {
                printf("No solution found\n");
                return;
            }
        }
    }

    for(int i = 0; i < color_count; i++) {
        if(count_colors[i] > 1) {
            printf("No solution found\n");
            return;
        }
    }

    printf("Solution found\n");
    for(int i = 0; i < num_nodes; i++) {
        printf("%d: %d\n", i, colors[i]);
    }
}

int main() {
    int graph[MAX_NODES][MAX_NODES] = {
        {0, 1, 0, 0, 0},
        {1, 0, 1, 0, 1},
        {0, 1, 0, 1, 0},
        {0, 0, 1, 0, 1},
        {0, 1, 0, 1, 0}
    };

    int num_nodes = 5;

    graph_coloring(graph, num_nodes);

    return 0;
}