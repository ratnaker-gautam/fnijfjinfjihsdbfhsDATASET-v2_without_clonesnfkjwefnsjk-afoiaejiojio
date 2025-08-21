//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Defining the number of vertices in the graph
#define V 5

// Defining the number of colors
#define C 3

// Function to check if the given vertex can be colored with the given color
// such that the graph remains properly colored
int isSafe(int graph[][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

// Recursive function to solve the graph coloring problem
int graphColoring(int graph[][V], int color[], int v) {
    // If all vertices have been colored, then the graph is properly colored
    if (v == V) {
        return 1;
    }

    // Iterate over all possible colors
    for (int c = 1; c <= C; c++) {
        // If the given vertex can be colored with the given color,
        // then recursively check if the remaining graph can be colored
        if (isSafe(graph, color, v, c)) {
            color[v] = c;

            // Recursive call to color the remaining graph
            if (graphColoring(graph, color, v + 1)) {
                return 1;
            }

            // If the recursive call fails, then backtrack and try a different color
            color[v] = 0;
        }
    }

    // If no color can be assigned to the given vertex, then the graph cannot be colored
    return 0;
}

// Main function
int main() {
    // Initializing the adjacency matrix to represent the graph
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 1, 0, 1},
        {1, 1, 0, 1, 1},
        {1, 0, 1, 0, 1},
        {0, 1, 1, 1, 0}
    };

    // Initializing the color array to represent the colors assigned to each vertex
    int color[V] = {0, 0, 0, 0, 0};

    // Checking if the graph can be colored with the given number of colors
    if (graphColoring(graph, color, 0)) {
        // If the graph can be colored, then printing the colors assigned to each vertex
        for (int i = 0; i < V; i++) {
            printf("Vertex %d: Color %d\n", i + 1, color[i]);
        }
    } else {
        printf("The graph cannot be colored with the given number of colors.\n");
    }

    return 0;
}