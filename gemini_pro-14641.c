//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100
#define MAX_COLORS 10

typedef struct {
    int num_vertices;
    int num_edges;
    int adj_matrix[MAX_VERTICES][MAX_VERTICES];
    int colors[MAX_VERTICES];
} graph_t;

void print_graph(graph_t *graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        for (int j = 0; j < graph->num_vertices; j++) {
            printf("%d ", graph->adj_matrix[i][j]);
        }
        printf("\n");
    }
}

int is_safe(graph_t *graph, int vertex, int color) {
    for (int i = 0; i < graph->num_vertices; i++) {
        if (graph->adj_matrix[vertex][i] == 1 && graph->colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

int graph_color(graph_t *graph, int vertex, int num_colors) {
    if (vertex == graph->num_vertices) {
        return 1;
    }

    for (int i = 1; i <= num_colors; i++) {
        if (is_safe(graph, vertex, i)) {
            graph->colors[vertex] = i;
            if (graph_color(graph, vertex + 1, num_colors)) {
                return 1;
            }
            graph->colors[vertex] = 0;
        }
    }

    return 0;
}

int main() {
    graph_t graph;
    memset(&graph, 0, sizeof(graph));

    graph.num_vertices = 5;
    graph.num_edges = 6;

    graph.adj_matrix[0][1] = 1;
    graph.adj_matrix[0][2] = 1;
    graph.adj_matrix[1][2] = 1;
    graph.adj_matrix[1][3] = 1;
    graph.adj_matrix[2][3] = 1;
    graph.adj_matrix[3][4] = 1;

    printf("Graph:\n");
    print_graph(&graph);

    int num_colors = 3;

    if (graph_color(&graph, 0, num_colors)) {
        printf("Graph colored with %d colors:\n", num_colors);
        for (int i = 0; i < graph.num_vertices; i++) {
            printf("Vertex %d: %d\n", i, graph.colors[i]);
        }
    } else {
        printf("Graph cannot be colored with %d colors.\n", num_colors);
    }

    return 0;
}