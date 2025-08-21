//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define V 5 // Number of vertices (changeable)

// Function to check if it's safe to assign color to vertex
int isSafe(int graph[V][V], int color[], int vertex, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[vertex][i] == 1 && color[i] == c)
            return 0; // Not safe to assign color c to vertex
    }
    return 1; // Safe to assign color c
}

// Function to solve the graph coloring problem using backtracking
int graphColoringUtil(int graph[V][V], int m, int color[], int vertex) {
    if (vertex == V) {
        return 1; // All vertices are colored
    }

    for (int c = 1; c <= m; c++) {
        if (isSafe(graph, color, vertex, c)) {
            color[vertex] = c; // Assign color c

            // Recursively color the next vertex
            if (graphColoringUtil(graph, m, color, vertex + 1))
                return 1;

            // Backtrack
            color[vertex] = 0; // Remove color
        }
    }
    return 0; // No color was assigned
}

// Function to initiate the graph coloring solution
int graphColoring(int graph[V][V], int m) {
    int color[V];
    for (int i = 0; i < V; i++)
        color[i] = 0; // Initialize color array

    if (graphColoringUtil(graph, m, color, 0) == 0) {
        printf("Solution does not exist\n");
        return 0;
    }

    // Print the solution
    printf("Solution exists: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++)
        printf("Vertex %d ---> Color %d\n", i, color[i]);
    return 1;
}

// Driver function
int main() {
    // Representation of the graph as an adjacency matrix
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 0},
        {1, 1, 1, 0, 0},
        {0, 1, 0, 0, 0}
    };

    int m = 3; // Number of colors

    // Function call to graph coloring
    graphColoring(graph, m);
    
    return 0;
}