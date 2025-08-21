//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define the number of vertices
#define N 6

// Define the colors
#define RED 1
#define GREEN 2
#define BLUE 3

// Define the graph
int graph[N][N] = {
    {0, 1, 1, 0, 0, 0},
    {1, 0, 1, 1, 0, 0},
    {1, 1, 0, 1, 1, 0},
    {0, 1, 1, 0, 1, 1},
    {0, 0, 1, 1, 0, 1},
    {0, 0, 0, 1, 1, 0}
};

// Define the colors of the vertices
int colors[N];

// Define the function to check if a vertex is safe to color with a given color
int isSafe(int v, int color) {
    for (int i = 0; i < N; i++) {
        if (graph[v][i] && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

// Define the function to color the graph
int colorGraph(int v) {
    // If all vertices have been colored, then the graph is colored
    if (v == N) {
        return 1;
    }

    // Try all colors
    for (int color = 1; color <= 3; color++) {
        // If it is safe to color the vertex with the given color
        if (isSafe(v, color)) {
            // Color the vertex with the given color
            colors[v] = color;

            // Recursively color the remaining vertices
            if (colorGraph(v + 1)) {
                return 1;
            }

            // If the graph cannot be colored with the given color, then uncolor the vertex
            colors[v] = 0;
        }
    }

    // If no color can be found, then the graph cannot be colored
    return 0;
}

// Define the main function
int main() {
    // Color the graph
    if (colorGraph(0)) {
        // Print the colors of the vertices
        for (int i = 0; i < N; i++) {
            printf("Vertex %d: %d\n", i, colors[i]);
        }
    } else {
        printf("The graph cannot be colored.\n");
    }

    return 0;
}