//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_VERTICES 100
#define MAX_EDGE_WEIGHT 1000

typedef struct Graph {
    int num_vertices;
    int **adjacency_matrix;
} Graph;

Graph *create_graph(int num_vertices) {
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    graph->num_vertices = num_vertices;
    graph->adjacency_matrix = (int **)calloc(num_vertices, sizeof(int *));
    for (int i = 0; i < num_vertices; i++) {
        graph->adjacency_matrix[i] = (int *)calloc(num_vertices, sizeof(int));
    }
    return graph;
}

void add_edge(Graph *graph, int source, int destination, int weight) {
    graph->adjacency_matrix[source][destination] = weight;
    graph->adjacency_matrix[destination][source] = weight;
}

void print_graph(Graph *graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("\nVertex %d: ", i);
        for (int j = 0; j < graph->num_vertices; j++) {
            if (graph->adjacency_matrix[i][j] > 0) {
                printf("(%d, %d) %d ", j, i, graph->adjacency_matrix[i][j]);
            }
        }
    }
}

int main() {
    int num_vertices = 5;
    Graph *graph = create_graph(num_vertices);

    add_edge(graph, 0, 1, 4);
    add_edge(graph, 0, 2, 2);
    add_edge(graph, 1, 2, 5);
    add_edge(graph, 1, 4, 3);
    add_edge(graph, 2, 3, 1);
    add_edge(graph, 3, 4, 6);

    print_graph(graph);

    free_graph(graph);
    return 0;
}

void free_graph(Graph *graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        free(graph->adjacency_matrix[i]);
    }
    free(graph->adjacency_matrix);
    free(graph);
}