//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define V 5 // Number of vertices in the graph

// Function to check if the current color assignment is valid
int isSafe(int graph[V][V], int colors[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] == 1 && colors[i] == c) {
            return 0; // Not safe
        }
    }
    return 1; // Safe
}

// Backtracking function to solve the graph coloring problem
int graphColoringUtil(int graph[V][V], int m, int colors[], int v) {
    if (v == V) {
        return 1; // All vertices have been colored
    }

    for (int c = 1; c <= m; c++) {
        if (isSafe(graph, colors, v, c)) {
            colors[v] = c; // Assign color c to vertex v

            if (graphColoringUtil(graph, m, colors, v + 1)) {
                return 1; // If successful return true
            }

            colors[v] = 0; // Backtrack
        }
    }
    return 0; // No solution
}

// Function to solve the graph coloring problem
int graphColoring(int graph[V][V], int m) {
    int* colors = (int*)malloc(V * sizeof(int));
    if (!colors) {
        printf("Memory allocation failed\n");
        return 0;
    }

    for (int i = 0; i < V; i++) {
        colors[i] = 0; // Initialize all vertices as uncolored
    }

    if (graphColoringUtil(graph, m, colors, 0) == 0) {
        printf("Solution does not exist\n");
        free(colors);
        return 0;
    }

    printf("Solution exists: Following are the assigned colors: \n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d ---> Color %d\n", i, colors[i]);
    }

    free(colors);
    return 1;
}

// Main function
int main() {
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 0, 0, 1},
        {0, 1, 1, 1, 0}
    };

    int m = 3; // Number of colors
    graphColoring(graph, m); // Call the graph coloring function

    return 0;
}