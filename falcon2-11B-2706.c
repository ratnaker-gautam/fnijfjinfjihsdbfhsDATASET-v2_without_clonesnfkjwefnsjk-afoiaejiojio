//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_COLORS 5

typedef struct {
    int color;
    int parent;
} Edge;

typedef struct {
    int num_nodes;
    int num_edges;
    int **adjacency_matrix;
    int *colors;
    Edge *edges;
} Graph;

void print_graph(Graph *graph) {
    printf("Graph:\n");
    for (int i = 0; i < graph->num_nodes; i++) {
        for (int j = 0; j < graph->num_nodes; j++) {
            printf("%d ", graph->adjacency_matrix[i][j]);
        }
        printf("\n");
    }
}

void add_edge(Graph *graph, int node1, int node2) {
    graph->adjacency_matrix[node1][node2] = 1;
    graph->adjacency_matrix[node2][node1] = 1;
}

void create_graph(Graph *graph) {
    graph->num_nodes = MAX_NODES;
    graph->num_edges = 0;
    graph->adjacency_matrix = (int **)malloc(graph->num_nodes * sizeof(int *));
    for (int i = 0; i < graph->num_nodes; i++) {
        graph->adjacency_matrix[i] = (int *)malloc(graph->num_nodes * sizeof(int));
        for (int j = 0; j < graph->num_nodes; j++) {
            graph->adjacency_matrix[i][j] = 0;
        }
    }
}

void dfs_color(Graph *graph, int node, int color) {
    graph->colors[node] = color;
    for (int i = 0; i < graph->num_nodes; i++) {
        if (graph->adjacency_matrix[node][i] == 1) {
            dfs_color(graph, i, color);
        }
    }
}

void bfs_color(Graph *graph, int color) {
    int visited[graph->num_nodes];
    memset(visited, 0, sizeof(visited));
    int queue[graph->num_nodes];
    memset(queue, 0, sizeof(queue));
    queue[0] = color;
    visited[color] = 1;
    while (queue[0]!= -1) {
        int node = queue[0];
        queue[0] = -1;
        for (int i = 0; i < graph->num_nodes; i++) {
            if (graph->adjacency_matrix[node][i] == 1 &&!visited[i]) {
                queue[0] = i;
                visited[i] = 1;
            }
        }
    }
}

int main() {
    Graph graph;
    create_graph(&graph);
    add_edge(&graph, 0, 1);
    add_edge(&graph, 0, 2);
    add_edge(&graph, 1, 3);
    add_edge(&graph, 2, 3);
    add_edge(&graph, 2, 4);
    add_edge(&graph, 3, 5);
    add_edge(&graph, 4, 5);
    print_graph(&graph);
    dfs_color(&graph, 0, 1);
    bfs_color(&graph, 1);
    printf("Colors: ");
    for (int i = 0; i < graph.num_nodes; i++) {
        printf("%d ", graph.colors[i]);
    }
    printf("\n");
    return 0;
}