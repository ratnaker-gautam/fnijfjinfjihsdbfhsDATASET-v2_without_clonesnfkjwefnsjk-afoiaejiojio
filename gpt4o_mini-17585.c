//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define V 5 // Number of vertices in the graph

// Function to print the solution
void printSolution(int color[]) {
    printf("Solution: \n");
    for (int i = 0; i < V; i++)
        printf("Vertex %d ---> Color %d\n", i, color[i]);
}

// Function to check if it is safe to color a vertex with a given color
int isSafe(int v, int graph[V][V], int color[], int c) {
    for (int i = 0; i < V; i++)
        if (graph[v][i] == 1 && color[i] == c)
            return 0;
    return 1;
}

// A recursive utility function to solve the m-coloring problem
int graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // Base case: If all vertices are assigned a color then return true
    if (v == V)
        return 1;

    // Consider this vertex v and try different colors
    for (int c = 1; c <= m; c++) {
        // Check if assignment of color c to v is possible
        if (isSafe(v, graph, color, c)) {
            color[v] = c; // Assign color c to vertex v

            // Recur to assign colors to the remaining vertices
            if (graphColoringUtil(graph, m, color, v + 1))
                return 1;

            // If assigning color c doesn't lead to a solution then remove it
            color[v] = 0; // Backtrack
        }
    }
    return 0; // If no color can be assigned to this vertex then return false
}

// The function to solve m-coloring problem using recursion
int graphColoring(int graph[V][V], int m) {
    int color[V]; // Store the color assigned to each vertex
    for (int i = 0; i < V; i++)
        color[i] = 0; // Initialize all vertices as uncolored

    // Call recursive utility function
    if (graphColoringUtil(graph, m, color, 0) == 0) {
        printf("No solution exists for the given graph and number of colors\n");
        return 0;
    }

    // Print the solution
    printSolution(color);
    return 1;
}

int main() {
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 0},
        {1, 1, 1, 0, 0},
        {0, 1, 0, 0, 0}
    };
    int m = 3; // Number of colors

    printf("Graph Coloring Problem\n");
    printf("Using %d colors\n", m);
    
    // Solve the problem
    graphColoring(graph, m);

    return 0;
}