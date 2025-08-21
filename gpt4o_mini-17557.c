//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define V 5 // Number of vertices
#define NO_COLOR -1

// Function to print the solution
void printSolution(int color[]) {
    printf("Vertex   Color\n");
    for (int i = 0; i < V; i++) {
        printf("  %d       %d\n", i, color[i]);
    }
}

// Function to check if the current color assignment is safe for vertex v
int isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] == 1 && color[i] == c) {
            return 0; // Not safe because adjacent vertex has the same color
        }
    }
    return 1; // Safe color for vertex v
}

// Utility function to solve the m-coloring problem
int graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // Base case: If all vertices are processed
    if (v == V) {
        return 1; // All vertices colored successfully
    }

    // Try different colors for vertex v
    for (int c = 0; c < m; c++) {
        // Check if assignment of color c to v is safe
        if (isSafe(graph, color, v, c)) {
            color[v] = c; // Assign color c to vertex v

            // Recur to assign colors to the rest of the vertices
            if (graphColoringUtil(graph, m, color, v + 1)) {
                return 1; // If successful, return true
            }

            // Backtrack: if assignment doesn't lead to a solution
            color[v] = NO_COLOR;
        }
    }
    return 0; // If no color can be assigned to this vertex
}

// Function to solve the m-coloring problem
int graphColoring(int graph[V][V], int m) {
    int color[V];
    for (int i = 0; i < V; i++) {
        color[i] = NO_COLOR; // Initialize all vertices as uncolored
    }

    // Start from the first vertex
    if (graphColoringUtil(graph, m, color, 0) == 0) {
        printf("Solution does not exist\n");
        return 0; // No solution exists
    }

    printSolution(color); // Print the successful coloring
    return 1;
}

int main() {
    // Input graph represented as an adjacency matrix
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 0},
        {1, 1, 1, 0, 1},
        {0, 1, 0, 1, 0}
    };

    int m = 3; // Number of colors available
    if (graphColoring(graph, m)) {
        printf("Graph successfully colored with %d colors.\n", m);
    } else {
        printf("No valid coloring found with %d colors.\n", m);
    }

    return 0;
}