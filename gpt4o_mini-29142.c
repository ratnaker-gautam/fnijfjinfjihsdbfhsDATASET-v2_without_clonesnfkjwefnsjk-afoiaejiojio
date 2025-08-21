//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define V 5  // Number of vertices in the graph

// Function to print the solution
void printSolution(int color[]) {
    printf("Solution: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++)
        printf("Vertex %d ---> Color %d\n", i, color[i]);
}

// A utility function to check if the current color assignment is safe for vertex v
int isSafe(int v, int graph[V][V], int color[], int c) {
    for (int i = 0; i < V; i++)
        if (graph[v][i] && c == color[i])
            return 0; // Not safe to assign this color
    return 1; // Safe
}

// Utility function to solve m-coloring problem
int graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // Base case: If all vertices are assigned a color then return true
    if (v == V)
        return 1;

    // Assign colors to the vertex v
    for (int c = 1; c <= m; c++) {
        // Check if assignment of color c to vertex v is safe
        if (isSafe(v, graph, color, c)) {
            color[v] = c; // Assign color c to vertex v

            // Recur to assign colors to the remaining vertices
            if (graphColoringUtil(graph, m, color, v + 1))
                return 1;

            // If assigning color c doesn't lead to a solution, remove it (backtrack)
            color[v] = 0;
        }
    }
    return 0; // Backtrack
}

// Function to solve m-coloring problem
void graphColoring(int graph[V][V], int m) {
    int color[V]; // Stores the color assignment to vertices

    // Initialize all vertices as uncolored
    for (int i = 0; i < V; i++)
        color[i] = 0;

    // Call the utility function to solve the m-coloring problem
    if (graphColoringUtil(graph, m, color, 0))
        printSolution(color);
    else
        printf("Solution does not exist\n");
}

// Main function
int main() {
    // Graph represented as an adjacency matrix
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 1, 0, 1},
        {1, 1, 0, 1, 0},
        {1, 0, 1, 0, 1},
        {0, 1, 0, 1, 0}
    };
    int m = 3; // Number of colors

    // Function call to graph coloring
    graphColoring(graph, m);

    return 0;
}