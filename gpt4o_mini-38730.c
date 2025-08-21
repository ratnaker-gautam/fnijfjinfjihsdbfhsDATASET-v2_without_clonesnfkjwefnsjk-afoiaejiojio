//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: Ada Lovelace
#include <stdio.h>
#include <stdbool.h>

#define V 5 // Number of vertices

// Function to output the current coloring of the graph
void printSolution(int color[]) {
    printf("Solution:\n");
    for (int i = 0; i < V; i++)
        printf("Vertex %d --> Color %d\n", i, color[i]);
}

// Checks whether it is safe to color a vertex with a given color
bool isSafe(int graph[V][V], int color[], int vertex, int c) {
    for (int i = 0; i < V; i++)
        if (graph[vertex][i] == 1 && color[i] == c)
            return false;
    return true;
}

// Recursive function to solve the coloring problem
bool graphColoringUtil(int graph[V][V], int m, int color[], int vertex) {
    // Base case: If all vertices are assigned a color
    if (vertex == V)
        return true;

    // Trying different colors for vertex
    for (int c = 1; c <= m; c++) {
        // Check if assignment of color c to vertex is safe
        if (isSafe(graph, color, vertex, c)) {
            color[vertex] = c; // Assign color c to vertex

            // Recur to assign colors to rest of the vertices
            if (graphColoringUtil(graph, m, color, vertex + 1))
                return true;

            // Backtrack
            color[vertex] = 0; // Reset color for backtracking
        }
    }
    return false; // If no color can be assigned
}

// Function to solve the m Coloring problem
bool graphColoring(int graph[V][V], int m) {
    int color[V]; // Stores color assignments for vertices
    for (int i = 0; i < V; i++)
        color[i] = 0; // Initialize colors to 0

    // Start with the first vertex
    if (graphColoringUtil(graph, m, color, 0) == false) {
        printf("Solution does not exist\n");
        return false;
    }

    printSolution(color); // Print the solution
    return true;
}

int main() {
    // A simple graph representation with 5 vertices
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 1, 0, 0},
        {1, 1, 0, 1, 1},
        {1, 0, 1, 0, 1},
        {0, 0, 1, 1, 0}
    };

    int m = 3; // Maximum number of colors

    // Solve the m Coloring problem
    graphColoring(graph, m);

    return 0;
}