//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: thoughtful
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define V 5 // Number of vertices in the graph

// Function to check if the current color assignment is safe for vertex v
bool isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return false;
        }
    }
    return true;
}

// Function to solve the graph coloring problem using backtracking
bool graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    if (v == V) {
        return true; // If all vertices are assigned a color
    }

    for (int c = 1; c <= m; c++) {
        if (isSafe(graph, color, v, c)) {
            color[v] = c; // Assign color c to vertex v

            // Recursively try to color the rest of the graph
            if (graphColoringUtil(graph, m, color, v + 1)) {
                return true;
            }

            color[v] = 0; // Backtrack
        }
    }
    return false; // If no colors can be assigned
}

// Function to solve graph coloring problem and print the result
void graphColoring(int graph[V][V], int m) {
    int color[V]; // Array to store colors assigned to vertices
    for (int i = 0; i < V; i++) {
        color[i] = 0; // Initialize all vertices to have no color
    }

    if (!graphColoringUtil(graph, m, color, 0)) {
        printf("Solution does not exist\n");
        return;
    }

    // Print the result
    printf("Solution exists: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d -> Color %d\n", i, color[i]);
    }
}

// Main function to run the program
int main() {
    // Example graph represented as an adjacency matrix
    // Graph:
    // (0)---(1)
    //  | \   |
    //  |  \  |
    // (2)---(3)
    //   \   /
    //    (4)

    int graph[V][V] = {
        {0, 1, 1, 1, 0}, // Vertex 0
        {1, 0, 0, 1, 0}, // Vertex 1
        {1, 0, 0, 1, 1}, // Vertex 2
        {1, 1, 1, 0, 0}, // Vertex 3
        {0, 0, 1, 0, 0}  // Vertex 4
    };

    int m = 3; // Number of colors
    graphColoring(graph, m); // Call the graphColoring function

    return 0;
}