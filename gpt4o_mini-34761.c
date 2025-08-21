//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 5 // Number of vertices

// Function to check if the current color assignment can be used
bool isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] == 1 && color[i] == c) {
            return false; // If adjacent vertex has the same color
        }
    }
    return true;
}

// Utility function to print the color assignment
void printSolution(int color[]) {
    printf("Assigned colors: ");
    for (int i = 0; i < V; i++) {
        printf("%d ", color[i]);
    }
    printf("\n");
}

// Recursive function to solve the graph coloring problem
bool graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // Base case: If all vertices are assigned a color
    if (v == V) {
        return true;
    }

    // Try different colors for vertex v
    for (int c = 1; c <= m; c++) {
        // Check if assignment of color c to vertex v is safe
        if (isSafe(graph, color, v, c)) {
            color[v] = c; // Assign color c to vertex v

            // Recur to assign colors to the rest of the vertices
            if (graphColoringUtil(graph, m, color, v + 1)) {
                return true; // If successful, return true
            }

            color[v] = 0; // Backtrack
        }
    }
    return false; // If no color can be assigned
}

// Function to solve the graph coloring problem using backtracking
bool graphColoring(int graph[V][V], int m) {
    int color[V];
    for (int i = 0; i < V; i++) {
        color[i] = 0; // Initialize all vertices with no color (0)
    }

    // Call the utility function to color the graph
    if (graphColoringUtil(graph, m, color, 0)) {
        printSolution(color); // Print the successful color assignment
        return true;
    }
    
    printf("No solution exists\n");
    return false; // Return false if no solution
}

// Main function
int main() {
    // Example graph represented as an adjacency matrix
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 0},
        {1, 1, 1, 0, 1},
        {0, 1, 0, 1, 0}
    };

    int m = 3; // Number of colors
    printf("Graph Coloring Problem\n\n");
    if (!graphColoring(graph, m)) {
        printf("Solution does not exist with %d colors\n", m);
    }
    return 0;
}