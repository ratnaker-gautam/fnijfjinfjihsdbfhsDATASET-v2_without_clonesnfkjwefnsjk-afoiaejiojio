//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define V 5  // Number of vertices in the graph

// Function to print the color assignment
void printSolution(int color[]) {
    printf("Solution exists: Following are the assigned colors \n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d ---> Color %d\n", i, color[i]);
    }
}

// A utility function to check if the current color assignment is safe for vertex v
int isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        // Check for adjacency and color match
        if (graph[v][i] && c == color[i]) {
            return 0; // Not safe
        }
    }
    return 1; // Safe
}

// Recursive function to solve the m-coloring problem
int graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // Base case: If all vertices are assigned a color then return true
    if (v == V) {
        return 1; // Solution found
    }

    // Try different colors for vertex v
    for (int c = 1; c <= m; c++) {
        // Check if assignment of color c to vertex v is valid
        if (isSafe(graph, color, v, c)) {
            color[v] = c; // Assign color

            // Recur to assign colors to the rest of the vertices
            if (graphColoringUtil(graph, m, color, v + 1)) {
                return 1; // Return true if solution found
            }

            // If assigning color c doesn't lead to a solution then remove it
            color[v] = 0; // Backtrack
        }
    }
    return 0; // No solution exists
}

// Function to solve the m-coloring problem
int graphColoring(int graph[V][V], int m) {
    // Initialize all vertices as uncolored
    int color[V];
    for (int i = 0; i < V; i++) {
        color[i] = 0; 
    }

    // Call the recursive function
    if (graphColoringUtil(graph, m, color, 0)) {
        printSolution(color);
        return 1; // Return true if coloring was successful
    } else {
        printf("Solution does not exist\n");
        return 0; // No solution exists
    }
}

int main() {
    // Example input: a graph represented as an adjacency matrix
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 0},
        {1, 1, 1, 0, 1},
        {0, 1, 0, 1, 0},
    };

    // Number of colors to be used
    int m = 3;

    // Try to color the graph
    graphColoring(graph, m);
    return 0;
}