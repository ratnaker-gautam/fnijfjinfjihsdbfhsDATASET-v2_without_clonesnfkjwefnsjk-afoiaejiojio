//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int** adj_matrix;
    int num_vertices;
} Graph;

void create_graph(Graph* graph, int num_vertices) {
    graph->num_vertices = num_vertices;
    graph->adj_matrix = (int**)calloc(num_vertices, sizeof(int*));
    for (int i = 0; i < num_vertices; i++) {
        graph->adj_matrix[i] = (int*)calloc(num_vertices, sizeof(int));
    }
}

void add_edge(Graph* graph, int src, int dest, int weight) {
    graph->adj_matrix[src][dest] = weight;
    graph->adj_matrix[dest][src] = weight;
}

void dfs_traverse(Graph* graph, int start_vertex, int visited[]) {
    visited[start_vertex] = 1;
    printf("Visited vertex %d\n", start_vertex);

    for (int i = 0; i < graph->num_vertices; i++) {
        if (graph->adj_matrix[start_vertex][i] != 0 && visited[i] == 0) {
            dfs_traverse(graph, i, visited);
        }
    }
}

int main() {
    int num_vertices, src;
    Graph graph;
    int* visited = (int*)calloc(graph.num_vertices, sizeof(int));

    create_graph(&graph, num_vertices = 5);
    add_edge(&graph, 0, 1, 1);
    add_edge(&graph, 0, 4, 4);
    add_edge(&graph, 1, 3, 2);
    add_edge(&graph, 1, 4, 3);
    add_edge(&graph, 2, 1, 1);
    add_edge(&graph, 3, 2, 1);
    add_edge(&graph, 4, 1, 1);

    dfs_traverse(&graph, src = 0, visited);

    free(visited);
    free_graph(&graph);

    return 0;
}

void free_graph(Graph* graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        free(graph->adj_matrix[i]);
    }
    free(graph->adj_matrix);
}