//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_VERTICES 1000
#define MIN_COLOR 0
#define MAX_COLOR 6

typedef struct {
    int adj_mat[MAX_VERTICES][MAX_VERTICES];
    int num_vertices;
} Graph;

void init_graph(Graph *graph, int num_vertices) {
    graph->num_vertices = num_vertices;
    int i, j;
    for (i = 0; i < num_vertices; ++i) {
        for (j = 0; j < num_vertices; ++j) {
            graph->adj_mat[i][j] = 0;
        }
    }
}

void add_edge(Graph *graph, int u, int v) {
    graph->adj_mat[u][v] = 1;
    graph->adj_mat[v][u] = 1;
}

bool is_valid_coloring(Graph *graph, int *coloring, int u, int color) {
    for (int v = 0; v < graph->num_vertices; ++v) {
        if ((graph->adj_mat[u][v] == 1) && (coloring[v] == color)) {
            return false;
        }
    }
    return true;
}

bool graph_coloring(Graph *graph, int *coloring, int current_color, int u) {
    if (u >= graph->num_vertices) {
        return true;
    }

    int next_color;
    for (next_color = current_color + 1; next_color <= MAX_COLOR; ++next_color) {
        if (is_valid_coloring(graph, coloring, u, next_color)) {
            coloring[u] = next_color;
            if (graph_coloring(graph, coloring, next_color, u + 1)) {
                return true;
            }
            coloring[u] = -1; // Backtracking
        }
    }

    return false;
}

void print_graph_coloring(Graph *graph, int *coloring) {
    printf("Graph Coloring:\n");
    for (int i = 0; i < graph->num_vertices; ++i) {
        printf("Vertex %d: Color %d\n", i, coloring[i]);
    }
}

int main() {
    srand(time(NULL));

    int num_vertices = 7;
    Graph graph;
    init_graph(&graph, num_vertices);

    for (int i = 0; i < num_vertices; ++i) {
        for (int j = i + 1; j < num_vertices; ++j) {
            if (rand() % 2 == 0) {
                add_edge(&graph, i, j);
            }
        }
    }

    int *coloring = calloc(num_vertices, sizeof(int));

    if (graph_coloring(&graph, coloring, MIN_COLOR, 0)) {
        print_graph_coloring(&graph, coloring);
    } else {
        printf("Graph Coloring is not possible for this graph.\n");
    }

    free(coloring);

    return 0;
}