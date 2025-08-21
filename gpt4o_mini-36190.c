//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: satisfied
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_VERTICES 10
#define NO_COLOR -1

typedef struct {
    int adjacency_matrix[MAX_VERTICES][MAX_VERTICES];
    int vertices_count;
} Graph;

void init_graph(Graph *graph, int vertices) {
    graph->vertices_count = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            graph->adjacency_matrix[i][j] = 0;
        }
    }
}

void add_edge(Graph *graph, int start, int end) {
    graph->adjacency_matrix[start][end] = 1;
    graph->adjacency_matrix[end][start] = 1; // Because it's an undirected graph
}

bool is_valid_color(Graph *graph, int vertex, int color, int *colors) {
    for (int i = 0; i < graph->vertices_count; i++) {
        if (graph->adjacency_matrix[vertex][i] == 1 && colors[i] == color) {
            return false;
        }
    }
    return true;
}

bool graph_coloring_util(Graph *graph, int m, int *colors, int vertex) {
    if (vertex == graph->vertices_count) {
        return true; // All vertices are colored
    }

    for (int c = 0; c < m; c++) {
        if (is_valid_color(graph, vertex, c, colors)) {
            colors[vertex] = c; // Assign color c to vertex

            if (graph_coloring_util(graph, m, colors, vertex + 1)) {
                return true;
            }

            // Backtrack
            colors[vertex] = NO_COLOR; 
        }
    }
    
    return false; // No solution found
}

void graph_coloring(Graph *graph, int m) {
    int *colors = (int *)malloc(graph->vertices_count * sizeof(int));
    for (int i = 0; i < graph->vertices_count; i++) {
        colors[i] = NO_COLOR;
    }

    if (graph_coloring_util(graph, m, colors, 0)) {
        printf("Solution exists: Following are the assigned colors:\n");
        for (int i = 0; i < graph->vertices_count; i++) {
            printf("Vertex %d --> Color %d\n", i, colors[i]);
        }
    } else {
        printf("No solution exists\n");
    }

    free(colors);
}

int main() {
    Graph graph;
    init_graph(&graph, 5); // Number of vertices

    add_edge(&graph, 0, 1);
    add_edge(&graph, 0, 2);
    add_edge(&graph, 1, 2);
    add_edge(&graph, 1, 3);
    add_edge(&graph, 2, 4);
    add_edge(&graph, 3, 4);

    int m = 3; // Number of colors
    graph_coloring(&graph, m);

    return 0;
}