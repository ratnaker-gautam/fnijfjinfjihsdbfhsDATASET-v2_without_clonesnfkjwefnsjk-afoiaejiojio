//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 5 // Number of vertices in the graph

// Function to print the solution
void printSolution(int color[]) {
    printf("Solution:\n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d ---> Color %d\n", i + 1, color[i]);
    }
}

// Checks if it's safe to assign color c to vertex v
bool isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] == 1 && color[i] == c) {
            return false; // An adjacent vertex has the same color
        }
    }
    return true;
}

// A recursive utility function to solve m-coloring problem
bool graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // Base case: If all vertices are assigned a color then return true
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
                return true;
            }
            
            // If assigning color c doesn't lead to a solution, remove it
            color[v] = 0;
        }
    }
    return false; // Backtrack
}

// Function to solve the m-coloring problem using backtracking
void graphColoring(int graph[V][V], int m) {
    int color[V]; // Array to store color assignments
    for (int i = 0; i < V; i++) {
        color[i] = 0; // Initialize all vertices as uncolored
    }
    
    // Call the recursive utility function
    if (graphColoringUtil(graph, m, color, 0) == false) {
        printf("Solution does not exist\n");
        return;
    }
    
    // Print the solution
    printSolution(color);
}

int main() {
    // Example graph representation (adjacency matrix)
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 0, 0, 1},
        {0, 1, 1, 1, 0}
    };

    int m = 3; // Number of colors
    graphColoring(graph, m);

    return 0;
}