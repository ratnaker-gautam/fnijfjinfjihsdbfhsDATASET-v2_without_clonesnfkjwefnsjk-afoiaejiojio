//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 100
#define MAX_COLORS 10

typedef struct vertex {
    int id;
    int color;
} vertex_t;

typedef struct edge {
    int u;
    int v;
} edge_t;

vertex_t graph[MAX_VERTICES];
int num_vertices;
int num_edges;

int color_count[MAX_COLORS];

void initialize_graph() {
    num_vertices = rand() % MAX_VERTICES + 1;
    num_edges = rand() % num_vertices + 1;

    printf("Graph with %d vertices and %d edges\n", num_vertices, num_edges);

    for (int i = 0; i < num_vertices; i++) {
        graph[i].id = i;
        graph[i].color = rand() % MAX_COLORS;
    }

    for (int i = 0; i < num_edges; i++) {
        int u = rand() % num_vertices;
        int v = rand() % num_vertices;

        edge_t edge = {u, v};
        printf("Edge %d: %d - %d\n", i, u, v);
    }
}

void print_graph() {
    for (int i = 0; i < num_vertices; i++) {
        printf("Vertex %d: Color %d\n", i, graph[i].color);
    }
}

void color_graph() {
    for (int i = 0; i < num_vertices; i++) {
        int color = rand() % MAX_COLORS;

        while (color_count[color] >= 2) {
            color = rand() % MAX_COLORS;
        }

        graph[i].color = color;
        color_count[color]++;
    }
}

int main() {
    srand(time(NULL));

    initialize_graph();
    color_graph();
    print_graph();

    return 0;
}