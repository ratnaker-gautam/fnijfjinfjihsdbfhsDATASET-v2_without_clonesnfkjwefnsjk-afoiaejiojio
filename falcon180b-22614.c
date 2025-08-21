//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define MAX_COLOR 7

int graph[V][V] = {
    {0, 4, 0, 0, 0, 0, 0, 0, 0},
    {4, 0, 8, 0, 0, 0, 0, 0, 0},
    {0, 8, 0, 8, 0, 0, 0, 0, 0},
    {0, 0, 8, 0, 2, 0, 0, 0, 0},
    {0, 0, 0, 2, 0, 1, 0, 0, 0},
    {0, 0, 0, 0, 1, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 8, 0},
    {0, 0, 0, 0, 0, 0, 8, 0, 7},
    {0, 0, 0, 0, 0, 0, 0, 7, 0}
};

int color[V] = {0};
int min_color = 1;

void init_color() {
    int i;
    for (i = 0; i < V; i++) {
        color[i] = 0;
    }
    min_color = 1;
}

void print_color() {
    int i;
    for (i = 0; i < V; i++) {
        printf("%d ", color[i]);
    }
    printf("\n");
}

void color_graph(int v) {
    int i;
    for (i = 0; i < V; i++) {
        if (graph[v][i] &&!color[i]) {
            color[i] = (color[v] + 1) % MAX_COLOR;
            color_graph(i);
        }
    }
}

void main() {
    int i, j;
    init_color();
    srand(time(NULL));
    int start_vertex = rand() % V;
    printf("Vertex %d is colored with %d\n", start_vertex, min_color);
    color[start_vertex] = min_color;
    color_graph(start_vertex);
    printf("The chromatic number of the graph is %d\n", min_color);
    print_color();
}