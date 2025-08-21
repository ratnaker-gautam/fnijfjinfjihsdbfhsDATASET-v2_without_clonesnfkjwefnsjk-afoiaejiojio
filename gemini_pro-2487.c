//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100

typedef struct {
    int num_vertices;
    int num_edges;
    int adjacency_matrix[MAX_VERTICES][MAX_VERTICES];
} Graph;

void create_graph(Graph *graph, int num_vertices) {
    graph->num_vertices = num_vertices;
    graph->num_edges = 0;

    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            graph->adjacency_matrix[i][j] = 0;
        }
    }
}

void add_edge(Graph *graph, int source, int destination) {
    graph->adjacency_matrix[source][destination] = 1;
    graph->adjacency_matrix[destination][source] = 1;
    graph->num_edges++;
}

void remove_edge(Graph *graph, int source, int destination) {
    graph->adjacency_matrix[source][destination] = 0;
    graph->adjacency_matrix[destination][source] = 0;
    graph->num_edges--;
}

bool is_connected(Graph *graph, int source, int destination) {
    return graph->adjacency_matrix[source][destination] == 1;
}

int main() {
    Graph graph;
    create_graph(&graph, 5);

    add_edge(&graph, 0, 1);
    add_edge(&graph, 1, 2);
    add_edge(&graph, 2, 3);
    add_edge(&graph, 3, 4);

    if (is_connected(&graph, 0, 4)) {
        printf("Vertices 0 and 4 are connected.\n");
    } else {
        printf("Vertices 0 and 4 are not connected.\n");
    }

    remove_edge(&graph, 2, 3);

    if (is_connected(&graph, 2, 3)) {
        printf("Vertices 2 and 3 are still connected.\n");
    } else {
        printf("Vertices 2 and 3 are no longer connected.\n");
    }

    return 0;
}