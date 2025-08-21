//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: cheerful
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define V 5  // Number of vertices in the graph
#define COLORS 3  // Number of colors to be used

// A cheerful function to print the color assignment
void printSolution(int color[]) {
    printf("Yay! We found a color assignment:\n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d -> Color %d\n", i, color[i]);
    }
}

// Function to check if the current color assignment is safe for vertex v
bool isSafe(int v, int graph[V][V], int color[], int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return false;
        }
    }
    return true;  // Safe to assign the color
}

// A cheerful recursive utility function to solve the coloring problem
bool graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // All vertices are assigned a color 
    if (v == V) {
        return true;  // We did it!
    }

    // Trying different colors for vertex v
    for (int c = 1; c <= m; c++) {
        if (isSafe(v, graph, color, c)) {
            color[v] = c;  // Assign color c to vertex v
            printf("Coloring vertex %d with color %d. What a colorful choice!\n", v, c);

            // Recur to assign colors to the remaining vertices
            if (graphColoringUtil(graph, m, color, v + 1)) {
                return true;  // Found a solution
            }

            // Backtrack: If we couldn't color the vertex, reset its color
            color[v] = 0;  // Reset color for backtracking
            printf("Oops! Backtracking from vertex %d. Trying another color!\n", v);
        }
    }

    return false;  // No solution found
}

// Main function to solve m-coloring problem
bool graphColoring(int graph[V][V], int m) {
    int color[V];  // Color assignment for vertices
    for (int i = 0; i < V; i++) {
        color[i] = 0;  // Initialize all vertices to a default color
    }

    // Call the utility function to solve the graph coloring problem
    if (graphColoringUtil(graph, m, color, 0)) {
        printSolution(color);  // Print the successful color assignment
        return true;
    }

    printf("Alas! No solution exists with %d colors! Let's try more colors next time!\n", m);
    return false; // No solution exists
}

int main() {
    // A cheerful sample graph (adjacency matrix)
    int graph[V][V] = {
        {0, 1, 1, 1, 0},  // Vertex 0 is connected to 1, 2, 3
        {1, 0, 0, 1, 1},  // Vertex 1 is connected to 0, 3, 4
        {1, 0, 0, 1, 0},  // Vertex 2 is connected to 0, 3
        {1, 1, 1, 0, 1},  // Vertex 3 is connected to 0, 1, 2, 4
        {0, 1, 0, 1, 0}   // Vertex 4 is connected to 1, 3
    };

    // Let's spread some colors! 
    graphColoring(graph, COLORS);

    return 0; // Hurrah! The program was a success!
}