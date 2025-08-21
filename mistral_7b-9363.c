//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#define MAX_VERTICES 10

typedef struct Graph {
    int adj_matrix[MAX_VERTICES][MAX_VERTICES];
    int num_vertices;
} Graph;

void add_vertex(Graph *graph, int vertex) {
    if (graph->num_vertices == MAX_VERTICES) {
        printf("Graph is full.\n");
        return;
    }
    graph->adj_matrix[graph->num_vertices][graph->num_vertices] = 1;
    graph->num_vertices++;
}

void add_edge(Graph *graph, int vertex1, int vertex2) {
    if (vertex1 >= MAX_VERTICES || vertex2 >= MAX_VERTICES || vertex1 < 0 || vertex2 < 0) {
        printf("Invalid vertices.\n");
        return;
    }
    if (vertex1 >= graph->num_vertices) {
        add_vertex(graph, vertex1);
    }
    if (vertex2 >= graph->num_vertices) {
        add_vertex(graph, vertex2);
    }
    graph->adj_matrix[vertex1][vertex2] = 1;
    graph->adj_matrix[vertex2][vertex1] = 1;
}

void print_graph(Graph graph) {
    for (int i = 0; i < graph.num_vertices; i++) {
        for (int j = 0; j < graph.num_vertices; j++) {
            printf("%d ", graph.adj_matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Graph graph = {.num_vertices = 0};
    add_vertex(&graph, 0);
    add_vertex(&graph, 1);
    add_vertex(&graph, 2);
    add_edge(&graph, 0, 1);
    add_edge(&graph, 1, 2);
    print_graph(graph);
    return 0;
}