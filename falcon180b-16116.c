//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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
int num_verts, num_edges;

void add_vertex(int x, int y) {
    if (num_verts >= MAX_VERTS) {
        printf("Error: Too many vertices\n");
        exit(1);
    }
    verts[num_verts].x = x;
    verts[num_verts].y = y;
    num_verts++;
}

void add_edge(int a, int b) {
    if (num_edges >= MAX_EDGES) {
        printf("Error: Too many edges\n");
        exit(1);
    }
    edges[num_edges].a = a;
    edges[num_edges].b = b;
    num_edges++;
}

void draw_edge(int a, int b) {
    Point p1 = verts[a];
    Point p2 = verts[b];
    printf("Line from (%d, %d) to (%d, %d)\n", p1.x, p1.y, p2.x, p2.y);
}

int main() {
    add_vertex(0, 0);
    add_vertex(1, 0);
    add_vertex(1, 1);
    add_vertex(0, 1);

    add_edge(0, 1);
    add_edge(1, 2);
    add_edge(2, 3);
    add_edge(3, 0);

    for (int i = 0; i < num_edges; i++) {
        draw_edge(edges[i].a, edges[i].b);
    }

    return 0;
}