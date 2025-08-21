//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_VERTS 1000
#define MAX_EDGES 2000

typedef struct {
    int x, y;
} vertex_t;

typedef struct {
    int a, b;
    int weight;
} edge_t;

vertex_t verts[MAX_VERTS];
edge_t edges[MAX_EDGES];
int num_verts = 0;
int num_edges = 0;

void add_edge(int a, int b, int weight) {
    edges[num_edges].a = a;
    edges[num_edges].b = b;
    edges[num_edges].weight = weight;
    num_edges++;
}

int main() {
    srand(time(NULL));

    // Create vertices
    for (int i = 0; i < 10; i++) {
        verts[i].x = rand() % 100;
        verts[i].y = rand() % 100;
    }

    // Connect vertices with edges
    add_edge(0, 1, rand() % 100);
    add_edge(1, 2, rand() % 100);
    add_edge(2, 3, rand() % 100);
    add_edge(3, 4, rand() % 100);
    add_edge(4, 5, rand() % 100);
    add_edge(5, 6, rand() % 100);
    add_edge(6, 7, rand() % 100);
    add_edge(7, 8, rand() % 100);
    add_edge(8, 9, rand() % 100);

    // Print graph
    printf("Graph:\n");
    for (int i = 0; i < num_verts; i++) {
        printf("Vertex %d: (%d, %d)\n", i, verts[i].x, verts[i].y);
    }
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: (%d, %d) weight: %d\n", i, edges[i].a, edges[i].b, edges[i].weight);
    }

    return 0;
}