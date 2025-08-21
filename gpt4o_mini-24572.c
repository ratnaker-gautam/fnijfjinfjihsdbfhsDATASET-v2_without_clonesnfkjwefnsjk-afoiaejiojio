//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 5 // Number of vertices in the graph

// A utility function to check if the current color assignment is safe for vertex v
bool isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return false;
        }
    }
    return true;
}

// A recursive utility function to solve the m Coloring problem
bool graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    if (v == V) {
        return true; // All vertices are assigned a color
    }

    for (int c = 1; c <= m; c++) {
        if (isSafe(graph, color, v, c)) {
            color[v] = c; // Assign color c to vertex v
            if (graphColoringUtil(graph, m, color, v + 1)) {
                return true;
            }
            color[v] = 0; // Backtrack
        }
    }
    return false; // No solution found
}

// This function solves the m Coloring problem using backtracking
void graphColoring(int graph[V][V], int m) {
    int color[V]; // Store colors assigned to vertices

    for (int i = 0; i < V; i++) {
        color[i] = 0; // Initialize all vertices as uncolored
    }

    if (graphColoringUtil(graph, m, color, 0) == false) {
        printf("Solution does not exist\n");
        return;
    }

    // Print the color assignment
    printf("Solution exists: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d ---> Color %d\n", i, color[i]);
    }
}

// Initialize a colorful graph as an art piece
void createGraph(int graph[V][V]) {
    // Create a colorful and complex art piece by manually assigning edges
    int tempGraph[V][V] = {
        {0, 1, 1, 1, 0}, // Vertex 0 connects to 1, 2, 3
        {1, 0, 0, 1, 1}, // Vertex 1 connects to 0, 3, 4
        {1, 0, 0, 1, 1}, // Vertex 2 connects to 0, 3, 4
        {1, 1, 1, 0, 0}, // Vertex 3 connects to 0, 1, 2
        {0, 1, 1, 0, 0}  // Vertex 4 connects to 1, 2
    };

    // Copy the tempGraph to the actual graph
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            graph[i][j] = tempGraph[i][j];
        }
    }
}

int main() {
    int graph[V][V];

    createGraph(graph); // Create the colorful graph

    int m = 3; // Number of colors to be assigned
    graphColoring(graph, m); // Solve the m Coloring problem

    return 0;
}