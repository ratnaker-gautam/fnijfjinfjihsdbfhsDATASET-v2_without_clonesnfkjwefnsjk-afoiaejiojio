//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_VERTICES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    double x, y;
} Vertex;

typedef struct {
    int id;
    Vertex *v1, *v2;
} Edge;

Edge edges[MAX_EDGES];
Vertex vertices[MAX_VERTICES];
int num_edges = 0;
int num_vertices = 0;

void add_edge(Vertex *v1, Vertex *v2) {
    Edge *e = &edges[num_edges++];
    e->id = num_edges - 1;
    e->v1 = v1;
    e->v2 = v2;
}

void add_vertex(double x, double y) {
    Vertex *v = &vertices[num_vertices++];
    v->id = num_vertices - 1;
    v->x = x;
    v->y = y;
}

void print_edges() {
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: %d -> %d\n", i, edges[i].v1->id, edges[i].v2->id);
    }
}

void print_vertices() {
    for (int i = 0; i < num_vertices; i++) {
        printf("Vertex %d: (%f, %f)\n", i, vertices[i].x, vertices[i].y);
    }
}

int main() {
    add_vertex(0, 0);
    add_vertex(1, 0);
    add_vertex(1, 1);
    add_vertex(0, 1);
    add_edge(&vertices[0], &vertices[1]);
    add_edge(&vertices[1], &vertices[2]);
    add_edge(&vertices[2], &vertices[3]);
    add_edge(&vertices[3], &vertices[0]);

    print_edges();
    print_vertices();

    return 0;
}