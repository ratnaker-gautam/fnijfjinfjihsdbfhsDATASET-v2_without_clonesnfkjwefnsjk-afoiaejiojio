//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define V 5 // Number of vertices

// Function to display the solution
void printSolution(int color[]) {
    printf("Solution: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d --> Color %d\n", i, color[i]);
    }
}

// A utility function to check if the current color assignment is safe for vertex v
int isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return 0; // Not safe if the color is already assigned to an adjacent vertex
        }
    }
    return 1; // Safe to assign color c to vertex v
}

// A recursive function to solve the graph coloring problem
int graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // Base case: If all vertices are assigned a color then return true
    if (v == V) {
        return 1;
    }

    // Trying different colors for vertex v
    for (int c = 1; c <= m; c++) {
        // Check if assignment of color c to v is safe
        if (isSafe(graph, color, v, c)) {
            color[v] = c; // Assign color c to vertex v

            // Recur to assign colors to the rest of the vertices
            if (graphColoringUtil(graph, m, color, v + 1)) {
                return 1;
            }

            // If assigning color c does not lead to a solution then remove it
            color[v] = 0; 
        }
    }
    return 0; // If no color can be assigned to this vertex then return false
}

// Function to solve the graph coloring problem
void graphColoring(int graph[V][V], int m) {
    int color[V]; // Array to store color assignments
    for (int i = 0; i < V; i++) {
        color[i] = 0; // Initialize all vertices with no color (0)
    }

    // Call the recursive utility function to color the graph
    if (graphColoringUtil(graph, m, color, 0) == 0) {
        printf("Solution does not exist\n");
        return;
    }

    // Print the solution
    printSolution(color);
}

// Driver program
int main() {
    // Define the adjacency matrix for the graph
    int graph[V][V] = {
        {0, 1, 1, 1, 0}, 
        {1, 0, 1, 0, 1}, 
        {1, 1, 0, 1, 0}, 
        {1, 0, 1, 0, 1}, 
        {0, 1, 0, 1, 0}
    };

    // Define the number of colors
    int m = 3;

    // Call the graph coloring function
    graphColoring(graph, m);

    return 0;
}