//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100
#define MAX_EDGES 500

typedef struct {
    int vertex;
    struct adjacency_list *next;
} edge;

typedef struct {
    int vertex;
    int in_degree;
    int out_degree;
    edge *adjacencies;
} vertex;

typedef struct {
    vertex *vertices[MAX_VERTICES];
    int num_vertices;
    int num_edges;
} graph;

void add_edge(graph *g, int from, int to) {
    edge *new_edge = (edge *) malloc(sizeof(edge));
    new_edge->vertex = to;
    new_edge->next = g->vertices[from]->adjacencies;
    g->vertices[from]->adjacencies = new_edge;
    g->vertices[to]->in_degree++;
    g->num_edges++;
}

void print_graph(graph *g) {
    for (int i = 0; i < g->num_vertices; i++) {
        printf("\nVertex %d: Outdegree=%d\n", g->vertices[i]->vertex, g->vertices[i]->out_degree);
        edge *current = g->vertices[i]->adjacencies;
        printf("Adjacencies: ");
        while (current != NULL) {
            printf(" %d", current->vertex);
            current = current->next;
        }
    }
}

int main() {
    graph *g = (graph *) malloc(sizeof(graph));
    g->num_vertices = 6;

    for (int i = 0; i < g->num_vertices; i++) {
        g->vertices[i] = (vertex *) malloc(sizeof(vertex));
        g->vertices[i]->vertex = i;
        g->vertices[i]->in_degree = 0;
        g->vertices[i]->out_degree = 0;
        g->vertices[i]->adjacencies = NULL;
    }

    add_edge(g, 0, 1);
    add_edge(g, 1, 2);
    add_edge(g, 1, 4);
    add_edge(g, 2, 3);
    add_edge(g, 2, 5);
    add_edge(g, 3, 2);
    add_edge(g, 3, 4);
    add_edge(g, 4, 1);
    add_edge(g, 4, 3);
    add_edge(g, 4, 5);
    add_edge(g, 5, 2);
    add_edge(g, 5, 4);

    print_graph(g);

    for (int i = 0; i < g->num_vertices; i++) {
        free(g->vertices[i]);
    }
    free(g);

    return 0;
}