//Gemma-7B DATASET v1.0 Category: Graph representation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Edge {
    char **dest;
    struct Edge *next;
} Edge;

typedef struct Graph {
    char **vertices;
    Edge **edges;
    int numVertices;
    int numEdges;
} Graph;

Graph *graph_create(int numVertices) {
    Graph *g = malloc(sizeof(Graph));
    g->vertices = malloc(sizeof(char *) * numVertices);
    g->edges = malloc(sizeof(Edge *) * numVertices);
    g->numVertices = numVertices;
    g->numEdges = 0;
    return g;
}

void graph_add_vertex(Graph *g, char *vertex) {
    g->vertices[g->numVertices++] = vertex;
}

void graph_add_edge(Graph *g, char *source, char *dest) {
    Edge *e = malloc(sizeof(Edge));
    e->dest = malloc(sizeof(char *) * g->numVertices);
    e->next = NULL;
    g->edges[g->numEdges++] = e;
    e->dest[0] = dest;
    e->dest[1] = NULL;
}

void graph_print(Graph *g) {
    for (int i = 0; i < g->numVertices; i++) {
        printf("%s:", g->vertices[i]);
        for (Edge *e = g->edges[i]; e; e = e->next) {
            printf(" -> %s", e->dest[0]);
        }
        printf("\n");
    }
}

int main() {
    Graph *g = graph_create(5);
    graph_add_vertex(g, "A");
    graph_add_vertex(g, "B");
    graph_add_vertex(g, "C");
    graph_add_vertex(g, "D");
    graph_add_vertex(g, "E");

    graph_add_edge(g, "A", "B");
    graph_add_edge(g, "A", "C");
    graph_add_edge(g, "B", "D");
    graph_add_edge(g, "C", "E");

    graph_print(g);

    return 0;
}