//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000
#define MAX_COLORS 10

int graph[MAX_NODES][MAX_NODES];
int visited[MAX_NODES];
int colors[MAX_NODES];
int num_colors;

void init_graph() {
    for (int i = 0; i < MAX_NODES; i++) {
        for (int j = 0; j < MAX_NODES; j++) {
            graph[i][j] = 0;
        }
    }
}

void add_edge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void dfs(int node, int color) {
    visited[node] = 1;
    colors[node] = color;
    num_colors++;

    for (int i = 0; i < MAX_NODES; i++) {
        if (graph[node][i] == 1 && visited[i] == 0) {
            dfs(i, (color + 1) % MAX_COLORS);
        }
    }
}

int main() {
    srand(time(NULL));

    init_graph();

    int num_nodes = rand() % MAX_NODES + 1;
    int num_edges = rand() % MAX_EDGES + 1;

    printf("Number of nodes: %d\n", num_nodes);
    printf("Number of edges: %d\n", num_edges);

    for (int i = 0; i < num_nodes; i++) {
        for (int j = i + 1; j < num_nodes; j++) {
            int edge = rand() % 2;
            if (edge == 1) {
                add_edge(i, j);
            }
        }
    }

    int max_colors = num_nodes - 1;
    while (num_colors < max_colors) {
        int start_node = rand() % num_nodes;
        dfs(start_node, rand() % MAX_COLORS);
    }

    printf("Graph colored with %d colors:\n", num_colors);
    for (int i = 0; i < num_nodes; i++) {
        printf("%d ", colors[i]);
    }

    return 0;
}