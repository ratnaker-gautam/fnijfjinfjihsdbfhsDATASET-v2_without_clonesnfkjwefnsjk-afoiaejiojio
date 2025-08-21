//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100

// Function to check if the color is safe for the vertex
bool isSafe(int graph[MAX_VERTICES][MAX_VERTICES], int color[], int v, int c) {
    for (int i = 0; i < MAX_VERTICES; i++) {
        if (graph[v][i] && color[i] == c) {
            return false;
        }
    }
    return true;
}

// Function to color the vertices using backtracking
bool graphColoring(int graph[MAX_VERTICES][MAX_VERTICES], int m, int color[], int v) {
    // If all the vertices are colored, return true
    if (v == MAX_VERTICES) {
        return true;
    }

    // Try all the colors for the current vertex
    for (int c = 1; c <= m; c++) {
        // If the color is safe for the current vertex, assign it
        if (isSafe(graph, color, v, c)) {
            color[v] = c;

            // Recursively color the remaining vertices
            if (graphColoring(graph, m, color, v + 1)) {
                return true;
            }

            // If the coloring fails, reset the color of the current vertex
            color[v] = 0;
        }
    }

    // If no color is safe for the current vertex, return false
    return false;
}

// Function to print the colored vertices
void printSolution(int color[]) {
    printf("Vertex    Color\n");
    for (int i = 0; i < MAX_VERTICES; i++) {
        printf("%d           %d\n", i, color[i]);
    }
}

// Driver code
int main() {
    // Create the graph
    int graph[MAX_VERTICES][MAX_VERTICES] = {
        {0, 1, 1, 1},
        {1, 0, 1, 0},
        {1, 1, 0, 1},
        {1, 0, 1, 0}
    };

    // Number of colors
    int m = 3;

    // Create the color array
    int color[MAX_VERTICES];
    for (int i = 0; i < MAX_VERTICES; i++) {
        color[i] = 0;
    }

    // Color the vertices
    if (graphColoring(graph, m, color, 0)) {
        printSolution(color);
    } else {
        printf("No solution exists for the given graph and number of colors.");
    }

    return 0;
}