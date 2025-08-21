//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>

#define MAX_NODES 100
#define MAX_EDGES 100

typedef struct vertex {
    int color;
    struct vertex* next;
} vertex_t;

typedef struct edge {
    int from, to;
} edge_t;

void initialize_graph(vertex_t* vertices, int num_vertices, edge_t* edges, int num_edges) {
    // Initialize the graph
    for (int i = 0; i < num_vertices; i++) {
        vertices[i].next = NULL;
    }

    // Add the edges
    for (int i = 0; i < num_edges; i++) {
        edge_t edge = edges[i];
        vertices[edge.from].next = &vertices[edge.to];
    }
}

bool is_valid_color(vertex_t* vertex, int color) {
    // Check if the color is valid for all adjacent vertices
    for (vertex_t* next = vertex->next; next!= NULL; next = next->next) {
        if (next->color == color) {
            return false;
        }
    }

    return true;
}

void graph_coloring(vertex_t* vertices, int num_vertices, edge_t* edges, int num_edges) {
    // Initialize the graph coloring
    for (int i = 0; i < num_vertices; i++) {
        vertices[i].color = i + 1;
    }

    // Perform the graph coloring
    while (true) {
        int min_color = INT_MAX;
        vertex_t* min_vertex = NULL;

        for (vertex_t* vertex = vertices; vertex!= NULL; vertex = vertex->next) {
            int color = vertex->color;

            if (is_valid_color(vertex, color)) {
                if (color < min_color) {
                    min_color = color;
                    min_vertex = vertex;
                }
            }
        }

        if (min_vertex == NULL) {
            break;
        }

        // Assign the color to the minimum vertex
        min_vertex->color = (min_vertex->color + 1) % MAX_NODES;

        // Reassign colors to adjacent vertices
        for (vertex_t* next = min_vertex->next; next!= NULL; next = next->next) {
            next->color = (next->color + 1) % MAX_NODES;
        }
    }
}

int main() {
    // Create the graph
    vertex_t vertices[MAX_NODES];
    edge_t edges[MAX_EDGES];
    int num_vertices = 6;
    int num_edges = 3;
    initialize_graph(vertices, num_vertices, edges, num_edges);

    // Perform the graph coloring
    graph_coloring(vertices, num_vertices, edges, num_edges);

    // Print the final coloring
    for (int i = 0; i < num_vertices; i++) {
        printf("Vertex %d: %d\n", i, vertices[i].color);
    }

    return 0;
}