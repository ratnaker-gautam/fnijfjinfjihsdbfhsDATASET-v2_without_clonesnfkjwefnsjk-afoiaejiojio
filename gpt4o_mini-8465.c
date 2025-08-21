//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define V 5  // Number of vertices in the graph

// Function to print the solution
void printSolution(int color[]) {
    printf("Solution Exists: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++)
        printf("Vertex %d ---> Color %d\n", i, color[i]);
}

// A utility function to check if the current color assignment is safe for vertex v
int isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && c == color[i])
            return 0; // Not safe
    }
    return 1; // Safe
}

// A recursive function to solve the m-coloring problem
int graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    if (v == V)
        return 1; // All vertices are processed

    for (int c = 1; c <= m; c++) {
        if (isSafe(graph, color, v, c)) {
            color[v] = c; // Assign color c to vertex v

            // Recur to assign colors to the remaining vertices
            if (graphColoringUtil(graph, m, color, v + 1))
                return 1;

            // If no color can be assigned, remove color (backtrack)
            color[v] = 0;
        }
    }
    return 0; // If no color can be assigned
}

// Function to solve the m-coloring problem
void graphColoring(int graph[V][V], int m) {
    int color[V]; // Store the color assignment
    for (int i = 0; i < V; i++)
        color[i] = 0; // Initialize all vertices as uncolored

    if (graphColoringUtil(graph, m, color, 0) == 0) {
        printf("Solution does not exist\n");
        return;
    }

    printSolution(color); // Print the solution
}

int main() {
    // Create a graph as an adjacency matrix
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 1},
        {1, 1, 1, 0, 1},
        {0, 1, 1, 1, 0}
    };
    int m = 3; // Number of colors

    graphColoring(graph, m); // Start coloring

    return 0;
}