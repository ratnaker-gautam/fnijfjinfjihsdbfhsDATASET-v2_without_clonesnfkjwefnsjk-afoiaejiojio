//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#define MAX_VERTICES 10

typedef struct Graph {
    int adj_matrix[MAX_VERTICES][MAX_VERTICES];
    int num_vertices;
} graph;

void initialize_graph(graph *g) {
    g->num_vertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adj_matrix[i][j] = 0;
        }
    }
}

void add_vertex(graph *g) {
    if (g->num_vertices >= MAX_VERTICES) {
        printf("Graph is full. Cannot add vertex.\n");
        return;
    }
    g->num_vertices++;
}

void add_edge(graph *g, int src, int dest) {
    if (src >= g->num_vertices || dest >= g->num_vertices) {
        printf("Invalid vertices. Cannot add edge.\n");
        return;
    }
    g->adj_matrix[src][dest] = 1;
    g->adj_matrix[dest][src] = 1;
}

void print_graph(graph g) {
    printf("Adjacency Matrix of Graph:\n");
    for (int i = 0; i < g.num_vertices; i++) {
        printf("\n");
        for (int j = 0; j < g.num_vertices; j++) {
            printf("%d ", g.adj_matrix[i][j]);
        }
    }
}

int main() {
    graph g;
    initialize_graph(&g);

    add_vertex(&g);
    add_vertex(&g);
    add_vertex(&g);

    add_edge(&g, 0, 1);
    add_edge(&g, 1, 0);
    add_edge(&g, 1, 2);
    add_edge(&g, 2, 1);

    print_graph(g);

    return 0;
}