//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: mathematical
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define V 5  // Number of vertices in the graph

// Function to print the solution
void printSolution(int color[]) {
    printf("Solution Exists: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++)
        printf("Vertex %d ---> Color %d\n", i + 1, color[i]);
}

// A utility function to check if the current color assignment is safe for vertex v
bool isSafe(int v, int graph[V][V], int color[], int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && c == color[i])
            return false;
    }
    return true;
}

// A recursive function to solve the m Coloring problem
bool graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // base case: If all vertices are assigned a color then return true
    if (v == V)
        return true;

    // Consider this vertex v and try different colors
    for (int c = 1; c <= m; c++) {
        // Check if assignment of color c to v is safe
        if (isSafe(v, graph, color, c)) {
            color[v] = c;  // Assign color c to v
            // Recursively assign colors to the remaining vertices
            if (graphColoringUtil(graph, m, color, v + 1))
                return true;
            // If assigning color c doesn't lead to a solution then remove it (backtrack)
            color[v] = 0;
        }
    }
    return false;
}

// Function to solve the m Coloring problem using backtracking
void graphColoring(int graph[V][V], int m) {
    int color[V];
    for (int i = 0; i < V; i++)
        color[i] = 0;  // Initialize all vertices as unassigned

    // Start the recursive algorithm
    if (!graphColoringUtil(graph, m, color, 0)) {
        printf("Solution does not exist");
        return;
    }

    printSolution(color);
}

// Driver program to test above functions
int main() {
    // Example graph represented as an adjacency matrix
    // Here we define a graph with 5 vertices and edges
    int graph[V][V] = {
        {0, 1, 1, 1, 0}, // Vertex 1 is connected to 2, 3
        {1, 0, 0, 1, 1}, // Vertex 2 is connected to 1, 4, 5
        {1, 0, 0, 1, 0}, // Vertex 3 is connected to 1, 4
        {1, 1, 1, 0, 0}, // Vertex 4 is connected to 1, 2, 3
        {0, 1, 0, 0, 0}  // Vertex 5 is connected to 2
    };

    int m = 3; // Number of colors
    graphColoring(graph, m); // Function call to color the graph
    return 0;
}