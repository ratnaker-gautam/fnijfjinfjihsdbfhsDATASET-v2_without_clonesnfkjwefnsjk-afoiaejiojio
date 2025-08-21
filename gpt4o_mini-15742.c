//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 5  // Number of vertices in the graph

// Function to print the solution
void printSolution(int color[]) {
    printf("Solution Exists: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d ---> Color %d\n", i, color[i]);
    }
}

// A utility function to check if the current color assignment is safe for vertex v
bool isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] == 1 && c == color[i]) {
            return false;
        }
    }
    return true;
}

// A recursive function to solve the graph coloring problem
bool graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // Base case: If all vertices are assigned a color then return true
    if (v == V) 
        return true;

    // Try different colors for vertex v
    for (int c = 1; c <= m; c++) {
        // Check if assignment of color c to v is safe
        if (isSafe(graph, color, v, c)) {
            color[v] = c;  // Assign color c to vertex v

            // Recur to assign colors to the rest of the vertices
            if (graphColoringUtil(graph, m, color, v + 1))
                return true;

            // If assigning color c doesn't lead to a solution then remove it
            color[v] = 0;  // Reset color
        }
    }
    return false;
}

// Function to solve the graph coloring problem using m colors
bool graphColoring(int graph[V][V], int m) {
    int *color = (int *)malloc(V * sizeof(int));
    for (int i = 0; i < V; i++)
        color[i] = 0;  // Initialize all vertices as uncolored

    // Start the recursive coloring
    if (graphColoringUtil(graph, m, color, 0) == false) {
        printf("Solution does not exist\n");
        free(color);
        return false;
    }

    // Solution found
    printSolution(color);
    free(color);
    return true;
}

// Function to initialize the graph
void initializeGraph(int graph[V][V]) {
    // Example graph, can be modified for different test cases
    int tempGraph[V][V] = { 
        { 0, 1, 1, 1, 0 },
        { 1, 0, 0, 1, 1 },
        { 1, 0, 0, 1, 1 },
        { 1, 1, 1, 0, 0 },
        { 0, 1, 1, 0, 0 }
    };
    
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            graph[i][j] = tempGraph[i][j];
}

int main() {
    int graph[V][V];

    // Initialize the graph
    initializeGraph(graph);

    // Define the number of colors
    int m = 3;  // For example, trying to color using 3 colors

    // Call the graph coloring function
    graphColoring(graph, m);

    return 0;
}