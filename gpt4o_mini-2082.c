//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 5 // Number of vertices (regions)
#define COLOR_COUNT 3 // Number of colors

// Function to check if the current color assignment is safe
bool isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) // Check for adjacent vertices
            return false;
    }
    return true;
}

// Recursive utility function to solve the graph coloring problem
bool graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    if (v == V) // If all vertices are assigned a color
        return true;

    for (int c = 1; c <= m; c++) { // Try different colors
        if (isSafe(graph, color, v, c)) {
            color[v] = c; // Assign color c to vertex v

            // Recursively assign colors to the remaining vertices
            if (graphColoringUtil(graph, m, color, v + 1))
                return true;

            color[v] = 0; // Backtrack (reset color)
        }
    }
    return false; // If no color can be assigned
}

// Function to solve the graph coloring problem
void graphColoring(int graph[V][V], int m) {
    int color[V]; // Array to store color assignments
    for (int i = 0; i < V; i++)
        color[i] = 0; // Initialize all vertices as uncolored

    if (!graphColoringUtil(graph, m, color, 0)) {
        printf("Sherlock could not find a coloring solution!\n");
        return;
    }

    // Print the solution
    printf("Sherlock has colored the regions as follows:\n");
    for (int i = 0; i < V; i++)
        printf("Region %d -> Color %d\n", i + 1, color[i]);
}

// Main function
int main() {
    // Representing the city regions as a graph using adjacency matrix
    int graph[V][V] = {
        {0, 1, 1, 1, 0}, // Region 1 neighbors with Region 2, 3
        {1, 0, 0, 1, 1}, // Region 2 neighbors with Region 1, 4, 5
        {1, 0, 0, 1, 0}, // Region 3 neighbors with Region 1, 4
        {1, 1, 1, 0, 0}, // Region 4 neighbors with Region 1, 2, 3
        {0, 1, 0, 0, 0}  // Region 5 neighbors with Region 2
    };

    printf("Welcome to the Baker Street - C Graph Coloring Problem!\n");
    printf("We will use %d colors to paint the city regions:\n", COLOR_COUNT);
    
    graphColoring(graph, COLOR_COUNT); // Solving the coloring problem
    
    return 0;
}