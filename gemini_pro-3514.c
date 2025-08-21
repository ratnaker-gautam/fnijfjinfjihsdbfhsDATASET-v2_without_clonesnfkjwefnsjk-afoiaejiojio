//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100

typedef struct edge {
    int vertex1;
    int vertex2;
} edge;

typedef struct graph {
    int num_vertices;
    int num_edges;
    edge edges[MAX_VERTICES * MAX_VERTICES];
} graph;

typedef struct color {
    int value;
    bool used;
} color;

color colors[MAX_VERTICES];
int num_colors;

bool is_safe(graph *g, int vertex, int color) {
    for (int i = 0; i < g->num_edges; i++) {
        if (g->edges[i].vertex1 == vertex) {
            if (colors[g->edges[i].vertex2].value == color) {
                return false;
            }
        } else if (g->edges[i].vertex2 == vertex) {
            if (colors[g->edges[i].vertex1].value == color) {
                return false;
            }
        }
    }
    return true;
}

bool graph_color(graph *g) {
    if (g->num_vertices == 0) {
        return true;
    }
    if (num_colors == 0) {
        return false;
    }
    for (int i = 0; i < g->num_vertices; i++) {
        for (int j = 0; j < num_colors; j++) {
            if (is_safe(g, i, colors[j].value) && !colors[j].used) {
                colors[j].used = true;
                if (graph_color(g)) {
                    return true;
                }
                colors[j].used = false;
            }
        }
    }
    return false;
}

int main() {
    graph g;
    g.num_vertices = 4;
    g.num_edges = 3;
    g.edges[0].vertex1 = 0;
    g.edges[0].vertex2 = 1;
    g.edges[1].vertex1 = 1;
    g.edges[1].vertex2 = 2;
    g.edges[2].vertex1 = 2;
    g.edges[2].vertex2 = 3;
    num_colors = 3;
    for (int i = 0; i < num_colors; i++) {
        colors[i].value = i;
        colors[i].used = false;
    }
    if (graph_color(&g)) {
        for (int i = 0; i < g.num_vertices; i++) {
            printf("Vertex %d is colored with %d\n", i, colors[colors[i].value].value);
        }
    } else {
        printf("Cannot color the graph with %d colors\n", num_colors);
    }
    return 0;
}