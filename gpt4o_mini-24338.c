//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define V 5 // Number of vertices in the graph

// Function to print the solution
void printSolution(int color[]) {
    printf("Solution exists: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++)
        printf("Vertex %d --->  Color %d\n", i, color[i]);
}

// A utility function to check if the current color assignment is safe for vertex v
int isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] == 1 && color[i] == c) {
            return 0; // Not safe since adjacent vertex has the same color
        }
    }
    return 1; // Safe to assign color c to vertex v
}

// A recursive utility function to solve the m-coloring problem
int graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // Base case: If all vertices are assigned a color then return true
    if (v == V) {
        return 1;
    }

    // Consider this vertex v and try different colors
    for (int c = 1; c <= m; c++) {
        // Check if assignment of color c to v is valid
        if (isSafe(graph, color, v, c)) {
            color[v] = c; // Assign color c to vertex v

            // Recur to assign colors to the remaining vertices
            if (graphColoringUtil(graph, m, color, v + 1)) {
                return 1;
            }

            // If assigning color c doesn't lead to a solution then remove it
            color[v] = 0; // Backtrack
        }
    }
    return 0; // If no color can be assigned to this vertex then return false
}

// Function to solve the m-coloring problem using backtracking
int graphColoring(int graph[V][V], int m) {
    int color[V]; // Stores the color assigned to each vertex

    // Initialize all vertices as unassigned
    for (int i = 0; i < V; i++) {
        color[i] = 0;
    }

    // Call the recursive utility function
    if (graphColoringUtil(graph, m, color, 0) == 0) {
        printf("Solution does not exist\n");
        return 0;
    }

    printSolution(color);
    return 1;
}

// Driver code
int main() {
    // Example graph represented as an adjacency matrix
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 1},
        {1, 1, 1, 0, 1},
        {0, 1, 1, 1, 0}
    };

    // Number of colors
    int m = 3;

    // Function call
    graphColoring(graph, m);

    return 0;
}