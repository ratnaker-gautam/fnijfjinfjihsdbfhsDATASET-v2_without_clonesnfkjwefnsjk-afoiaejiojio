//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX_VERTICES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    double x, y;
} Vertex;

typedef struct {
    int start, end;
    double weight;
} Edge;

Vertex vertices[MAX_VERTICES];
Edge edges[MAX_EDGES];
int num_vertices, num_edges;

void add_vertex(double x, double y) {
    if (num_vertices >= MAX_VERTICES) {
        printf("Error: Too many vertices.\n");
        exit(1);
    }
    vertices[num_vertices].id = num_vertices;
    vertices[num_vertices].x = x;
    vertices[num_vertices].y = y;
    num_vertices++;
}

void add_edge(int start, int end, double weight) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Too many edges.\n");
        exit(1);
    }
    edges[num_edges].start = start;
    edges[num_edges].end = end;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_graph() {
    printf("Graph:\n");
    for (int i = 0; i < num_vertices; i++) {
        printf("Vertex %d: (%f, %f)\n", i, vertices[i].x, vertices[i].y);
    }
    printf("\nEdges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: (%d -> %d, weight %f)\n", i, edges[i].start, edges[i].end, edges[i].weight);
    }
}

int main() {
    num_vertices = 0;
    num_edges = 0;

    add_vertex(0, 0);
    add_vertex(1, 1);
    add_vertex(2, 2);
    add_vertex(3, 3);

    add_edge(0, 1, 5.0);
    add_edge(1, 2, 3.0);
    add_edge(2, 3, 2.0);

    print_graph();

    return 0;
}