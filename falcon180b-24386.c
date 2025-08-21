//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: complete
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define MAX_VERTS 1000
#define MAX_EDGES 2000

typedef struct {
    int x, y;
} Point;

typedef struct {
    int a, b;
} Edge;

Point verts[MAX_VERTS];
Edge edges[MAX_EDGES];
int num_verts = 0;
int num_edges = 0;

void add_vertex(int x, int y) {
    verts[num_verts].x = x;
    verts[num_verts].y = y;
    num_verts++;
}

void add_edge(int a, int b) {
    edges[num_edges].a = a;
    edges[num_edges].b = b;
    num_edges++;
}

void print_solution() {
    printf("Solution:\n");
    for (int i = 0; i < num_verts; i++) {
        printf("Vertex %d: (%d, %d)\n", i, verts[i].x, verts[i].y);
    }
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: (%d, %d)\n", i, edges[i].a, edges[i].b);
    }
}

int main() {
    add_vertex(0, 0);
    add_vertex(1, 0);
    add_vertex(0, 1);
    add_vertex(1, 1);
    add_edge(0, 1);
    add_edge(1, 2);
    add_edge(2, 3);
    add_edge(3, 0);
    print_solution();
    return 0;
}