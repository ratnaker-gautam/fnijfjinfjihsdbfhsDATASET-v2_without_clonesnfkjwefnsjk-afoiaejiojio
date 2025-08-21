//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 50
#define MAX_NAME_LENGTH 30

typedef struct Edge {
    int dest;
    struct Edge* next;
} Edge;

typedef struct Vertex {
    char name[MAX_NAME_LENGTH];
    Edge* edges;
} Vertex;

typedef struct Graph {
    Vertex vertices[MAX_VERTICES];
    int num_vertices;
} Graph;

void init_graph(Graph* g) {
    g->num_vertices = 0;
}

int add_vertex(Graph* g, const char* name) {
    if (g->num_vertices >= MAX_VERTICES)
        return -1;  // Graph is full

    strcpy(g->vertices[g->num_vertices].name, name);
    g->vertices[g->num_vertices].edges = NULL;
    return g->num_vertices++;
}

void add_edge(Graph* g, int src, int dest) {
    Edge* edge = (Edge*)malloc(sizeof(Edge));
    edge->dest = dest;
    edge->next = g->vertices[src].edges;
    g->vertices[src].edges = edge;
}

void print_graph(const Graph* g) {
    for (int i = 0; i < g->num_vertices; i++) {
        printf("Vertex %s:\n", g->vertices[i].name);
        Edge* edge = g->vertices[i].edges;
        while (edge != NULL) {
            printf(" -> %s\n", g->vertices[edge->dest].name);
            edge = edge->next;
        }
    }
}

void free_graph(Graph* g) {
    for (int i = 0; i < g->num_vertices; i++) {
        Edge* edge = g->vertices[i].edges;
        while (edge != NULL) {
            Edge* temp = edge;
            edge = edge->next;
            free(temp);
        }
    }
}

void aristotle_style_edges(Graph* g) {
    printf("\nThe connections resemble an intricate web of deductions:\n");
    for (int i = 0; i < g->num_vertices; i++) {
        Edge* edge = g->vertices[i].edges;
        printf("From the keen mind of %s:\n", g->vertices[i].name);
        while (edge != NULL) {
            printf(" - Connected to %s, a potential clue.\n", g->vertices[edge->dest].name);
            edge = edge->next;
        }
    }
}

int main() {
    Graph g;
    init_graph(&g);

    int sherlock = add_vertex(&g, "Sherlock Holmes");
    int watson = add_vertex(&g, "Dr. John Watson");
    int moriarty = add_vertex(&g, "Professor Moriarty");
    int lestrade = add_vertex(&g, "Inspector Lestrade");
    int irene = add_vertex(&g, "Irene Adler");

    if (sherlock < 0 || watson < 0 || moriarty < 0 || lestrade < 0 || irene < 0) {
        fprintf(stderr, "Failed to add vertices.\n");
        return EXIT_FAILURE;
    }

    add_edge(&g, sherlock, watson);
    add_edge(&g, sherlock, moriarty);
    add_edge(&g, watson, lestrade);
    add_edge(&g, irene, moriarty);
    add_edge(&g, moriarty, lestrade);

    printf("Graph representation of characters in the story:\n");
    print_graph(&g);
    aristotle_style_edges(&g);

    free_graph(&g);
    return EXIT_SUCCESS;
}