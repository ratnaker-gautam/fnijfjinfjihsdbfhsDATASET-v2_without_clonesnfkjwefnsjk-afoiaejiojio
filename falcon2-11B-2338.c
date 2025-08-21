//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_STEPS 1000000

typedef struct {
    int row;
    int col;
} vertex;

typedef struct {
    vertex *vertices;
    int num_vertices;
    int num_edges;
} graph;

void initialize_graph(graph *g) {
    g->num_vertices = 0;
    g->num_edges = 0;
    g->vertices = (vertex *)malloc(sizeof(vertex) * MAX_ROWS * MAX_COLS);
    if (g->vertices == NULL) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }
}

void add_edge(graph *g, int r1, int c1, int r2, int c2) {
    int i, j;
    vertex v;

    v.row = r1;
    v.col = c1;

    for (i = 0; i < g->num_vertices; i++) {
        for (j = 0; j < g->num_vertices; j++) {
            if (i!= j && (v.row == g->vertices[i].row || v.row == g->vertices[j].row) && (v.col == g->vertices[i].col || v.col == g->vertices[j].col)) {
                g->vertices[j].row = v.row;
                g->vertices[j].col = v.col;
                g->num_edges++;
            }
        }
    }
}

void percolate(graph *g, int r1, int c1, int r2, int c2) {
    int i, j;
    vertex v;

    v.row = r1;
    v.col = c1;

    for (i = 0; i < g->num_vertices; i++) {
        for (j = 0; j < g->num_vertices; j++) {
            if (i!= j && (v.row == g->vertices[i].row || v.row == g->vertices[j].row) && (v.col == g->vertices[i].col || v.col == g->vertices[j].col)) {
                if (g->vertices[j].row == v.row && g->vertices[j].col == v.col) {
                    g->vertices[j].row = 0;
                    g->vertices[j].col = 0;
                    g->num_edges--;
                }
            }
        }
    }
}

int main() {
    graph g;
    int r1, c1, r2, c2, steps;
    srand(time(NULL));

    initialize_graph(&g);
    for (steps = 0; steps < MAX_STEPS; steps++) {
        r1 = rand() % MAX_ROWS;
        c1 = rand() % MAX_COLS;
        r2 = rand() % MAX_ROWS;
        c2 = rand() % MAX_COLS;

        if (r1!= r2 && c1!= c2) {
            add_edge(&g, r1, c1, r2, c2);
        } else {
            percolate(&g, r1, c1, r2, c2);
        }
    }

    printf("Number of edges: %d\n", g.num_edges);
    return 0;
}