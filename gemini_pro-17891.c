//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100
#define MAX_EDGES 1000

typedef struct {
    int num_vertices;
    int num_edges;
    int adjacency_matrix[MAX_VERTICES][MAX_VERTICES];
} Graph;

Graph* create_graph(int num_vertices, int num_edges) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->num_vertices = num_vertices;
    graph->num_edges = num_edges;
    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            graph->adjacency_matrix[i][j] = 0;
        }
    }
    return graph;
}

void add_edge(Graph* graph, int v1, int v2) {
    graph->adjacency_matrix[v1][v2] = 1;
    graph->adjacency_matrix[v2][v1] = 1;
}

void print_graph(Graph* graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        for (int j = 0; j < graph->num_vertices; j++) {
            printf("%d ", graph->adjacency_matrix[i][j]);
        }
        printf("\n");
    }
}

int is_safe(Graph* graph, int vertex, int color, int* colors) {
    for (int i = 0; i < graph->num_vertices; i++) {
        if (graph->adjacency_matrix[vertex][i] == 1 && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

int graph_coloring(Graph* graph, int* colors, int vertex, int num_colors) {
    if (vertex == graph->num_vertices) {
        return 1;
    }
    for (int i = 1; i <= num_colors; i++) {
        if (is_safe(graph, vertex, i, colors)) {
            colors[vertex] = i;
            if (graph_coloring(graph, colors, vertex + 1, num_colors)) {
                return 1;
            }
            colors[vertex] = 0;
        }
    }
    return 0;
}

int main() {
    int num_vertices, num_edges;
    printf("Enter the number of vertices and edges: ");
    scanf("%d %d", &num_vertices, &num_edges);
    Graph* graph = create_graph(num_vertices, num_edges);
    printf("Enter the edges (v1 v2): ");
    for (int i = 0; i < num_edges; i++) {
        int v1, v2;
        scanf("%d %d", &v1, &v2);
        add_edge(graph, v1, v2);
    }
    int num_colors;
    printf("Enter the number of colors: ");
    scanf("%d", &num_colors);
    int colors[num_vertices];
    memset(colors, 0, sizeof(colors));
    if (graph_coloring(graph, colors, 0, num_colors)) {
        printf("The graph can be colored with %d colors.\n", num_colors);
        for (int i = 0; i < num_vertices; i++) {
            printf("Vertex %d is colored with color %d.\n", i, colors[i]);
        }
    } else {
        printf("The graph cannot be colored with %d colors.\n", num_colors);
    }
    return 0;
}