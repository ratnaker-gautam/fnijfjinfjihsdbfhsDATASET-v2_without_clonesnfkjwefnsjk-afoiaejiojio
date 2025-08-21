//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

// Number of colors
#define COLORS 3

// Number of vertices
#define N 4

// adjacency matrix
int adj[N][N] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
};

// color array
int color[N];

// isSafe function to check if it is safe to assign color 'col' to vertex 'v'
int isSafe(int v, int col) {
    for (int i = 0; i < N; i++) {
        if (adj[v][i] && color[i] == col) {
            return 0;
        }
    }
    return 1;
}

// graphColoring function to assign colors to vertices
int graphColoring(int v) {
    if (v == N) {
        return 1;
    }

    for (int c = 0; c < COLORS; c++) {
        if (isSafe(v, c)) {
            color[v] = c;

            if (graphColoring(v + 1)) {
                return 1;
            }

            color[v] = -1;
        }
    }

    return 0;
}

// main function
int main() {
    // initialize color array to -1
    for (int i = 0; i < N; i++) {
        color[i] = -1;
    }

    // check if the graph can be colored with 3 colors
    if (graphColoring(0)) {
        printf("Graph can be colored with 3 colors.\n");
        for (int i = 0; i < N; i++) {
            printf("Color of vertex %d: %d\n", i, color[i]);
        }
    } else {
        printf("Graph cannot be colored with 3 colors.\n");
    }

    return 0;
}