//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define N 6
#define M 9

// Graph represented as adjacency matrix
int graph[N][N] = {
    {0, 1, 1, 0, 0, 0},
    {1, 0, 1, 0, 0, 0},
    {1, 1, 0, 1, 1, 0},
    {0, 0, 1, 0, 1, 0},
    {0, 0, 1, 1, 0, 1},
    {0, 0, 0, 0, 1, 0}
};

// Number of colors available
#define NCOLORS 3

// Function to check if a color is valid for a vertex
int is_valid_color(int vertex, int color, int colors[N]) {
    for (int i = 0; i < vertex; i++) {
        if (colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

// Function to print the graph
void print_graph() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (graph[i][j] == 1) {
                printf(" %d ", j + 1);
            }
        }
        printf("\n");
    }
}

// Function to color the graph
void color_graph(int vertex, int colors[N]) {
    int color = 1;
    while (1) {
        if (is_valid_color(vertex, color, colors)) {
            colors[vertex - 1] = color;
            vertex--;
            if (vertex == 0) {
                break;
            }
        }
        color++;
    }
}

// Function to initialize the colors array
void init_colors(int colors[N]) {
    int i;
    for (i = 0; i < N; i++) {
        colors[i] = 0;
    }
}

int main() {
    int colors[N];
    init_colors(colors);
    color_graph(N, colors);
    printf("Colors:\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");
    return 0;
}