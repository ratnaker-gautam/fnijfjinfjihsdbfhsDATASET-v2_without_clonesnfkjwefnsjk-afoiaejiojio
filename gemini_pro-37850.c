//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VERTICES 100
#define MAX_EDGES 1000

typedef struct {
    int num_vertices;
    int num_edges;
    int adjacency_matrix[MAX_VERTICES][MAX_VERTICES];
} Graph;

typedef struct {
    int color;
    int visited;
} Vertex;

void init_graph(Graph *graph, int num_vertices, int num_edges) {
    graph->num_vertices = num_vertices;
    graph->num_edges = num_edges;

    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            graph->adjacency_matrix[i][j] = 0;
        }
    }
}

void add_edge(Graph *graph, int vertex1, int vertex2) {
    graph->adjacency_matrix[vertex1][vertex2] = 1;
    graph->adjacency_matrix[vertex2][vertex1] = 1;
}

void print_graph(Graph *graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        for (int j = 0; j < graph->num_vertices; j++) {
            printf("%d ", graph->adjacency_matrix[i][j]);
        }
        printf("\n");
    }
}

void init_vertex(Vertex *vertex) {
    vertex->color = -1;
    vertex->visited = 0;
}

int is_safe(Graph *graph, Vertex *vertices, int vertex, int color) {
    for (int i = 0; i < graph->num_vertices; i++) {
        if (graph->adjacency_matrix[vertex][i] == 1 && vertices[i].color == color) {
            return 0;
        }
    }
    return 1;
}

int graph_coloring(Graph *graph, Vertex *vertices, int vertex) {
    if (vertex == graph->num_vertices) {
        return 1;
    }

    for (int color = 0; color < 4; color++) {
        if (is_safe(graph, vertices, vertex, color)) {
            vertices[vertex].color = color;

            if (graph_coloring(graph, vertices, vertex + 1)) {
                return 1;
            }

            vertices[vertex].color = -1;
        }
    }

    return 0;
}

int main() {
    srand(time(NULL));

    Graph graph;
    init_graph(&graph, 10, 20);

    for (int i = 0; i < graph.num_edges; i++) {
        int vertex1 = rand() % graph.num_vertices;
        int vertex2 = rand() % graph.num_vertices;

        if (vertex1 != vertex2) {
            add_edge(&graph, vertex1, vertex2);
        }
    }

    Vertex vertices[MAX_VERTICES];

    for (int i = 0; i < graph.num_vertices; i++) {
        init_vertex(&vertices[i]);
    }

    if (graph_coloring(&graph, vertices, 0)) {
        printf("Graph coloring successful.\n");
    } else {
        printf("Graph coloring failed.\n");
    }

    return 0;
}