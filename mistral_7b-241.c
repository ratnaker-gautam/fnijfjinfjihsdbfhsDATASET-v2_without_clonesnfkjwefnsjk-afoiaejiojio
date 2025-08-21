//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 5

typedef struct {
    int adj_matrix[MAX_VERTICES][MAX_VERTICES];
    int num_vertices;
} Graph;

void create_graph(Graph *graph) {
    int i, j, weight;

    graph->num_vertices = MAX_VERTICES;

    for (i = 0; i < MAX_VERTICES; i++) {
        for (j = 0; j < MAX_VERTICES; j++) {
            graph->adj_matrix[i][j] = 0;
        }
    }

    graph->adj_matrix[0][1] = 5;
    graph->adj_matrix[0][2] = 3;
    graph->adj_matrix[1][0] = 5;
    graph->adj_matrix[1][3] = 2;
    graph->adj_matrix[2][0] = 3;
    graph->adj_matrix[2][1] = 4;
    graph->adj_matrix[2][4] = 6;
    graph->adj_matrix[3][1] = 2;
    graph->adj_matrix[3][2] = 4;
    graph->adj_matrix[3][4] = 7;
    graph->adj_matrix[4][2] = 6;
    graph->adj_matrix[4][3] = 7;
}

void print_graph(Graph graph) {
    int i, j;

    for (i = 0; i < graph.num_vertices; i++) {
        printf("\nVertex %d: ", i);
        for (j = 0; j < graph.num_vertices; j++) {
            printf(" %d", graph.adj_matrix[i][j]);
        }
    }
}

int main() {
    Graph graph;
    create_graph(&graph);
    print_graph(graph);

    return 0;
}