//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define C 4
#define N 100

int graph[V][V] = {
    {0, 1, 0, 0},
    {1, 0, 1, 0},
    {0, 1, 0, 1},
    {0, 0, 1, 0},
    {0, 1, 0, 1},
    {1, 0, 1, 0},
    {0, 1, 0, 0},
    {0, 0, 1, 0},
    {1, 0, 0, 0}
};

int color[V];

void init_graph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = rand() % 2; // Initialize graph with random edges
        }
    }
}

int is_valid(int v, int c) {
    int i;
    for (i = 0; i < V; i++) {
        if (graph[v][i] == 1 && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

void color_graph() {
    int i, j;
    for (i = 0; i < V; i++) {
        color[i] = rand() % C; // Initialize colors with random values
    }
}

void print_graph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j] == 1) {
                printf("%d -- %d\n", i, j);
            }
        }
    }
}

void print_colors() {
    int i;
    for (i = 0; i < V; i++) {
        printf("%d ", color[i]);
    }
    printf("\n");
}

int main() {
    int i, j, k;
    srand(time(0));
    init_graph();
    color_graph();
    print_graph();
    print_colors();
    return 0;
}