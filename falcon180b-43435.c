//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_COLORS 1000

int graph[MAX_NODES][MAX_NODES] = {0};
int colors[MAX_NODES] = {0};
int num_colors = 0;

void init_graph() {
    int i, j, k;
    for (i = 0; i < MAX_NODES; i++) {
        for (j = 0; j < MAX_NODES; j++) {
            graph[i][j] = 0;
        }
    }
}

void add_edge(int i, int j) {
    graph[i][j] = 1;
}

void dfs_color(int node, int color) {
    colors[node] = color;
    for (int i = 0; i < MAX_NODES; i++) {
        if (graph[node][i] == 1 && colors[i] == 0) {
            dfs_color(i, color + 1);
        } else if (graph[node][i] == 1 && colors[i]!= color) {
            printf("Error: Graph is not valid.\n");
            exit(1);
        }
    }
}

int main() {
    srand(time(NULL));

    init_graph();

    int num_nodes, num_edges;
    printf("Enter number of nodes: ");
    scanf("%d", &num_nodes);
    printf("Enter number of edges: ");
    scanf("%d", &num_edges);

    int i, j, k;
    for (i = 0; i < num_nodes; i++) {
        colors[i] = 0;
    }

    for (i = 0; i < num_edges; i++) {
        int node1, node2;
        printf("Enter nodes for edge %d: ", i+1);
        scanf("%d %d", &node1, &node2);
        add_edge(node1, node2);
    }

    dfs_color(0, 1);

    printf("Colors:\n");
    for (i = 0; i < num_nodes; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");

    return 0;
}