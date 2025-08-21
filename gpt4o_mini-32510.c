//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 5 // Number of vertices in the graph

// A utility function to check if the current color assignment is safe for vertex v
bool isSafe(int v, int graph[V][V], int color[], int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return false;
        }
    }
    return true;
}

// A recursive function to solve the m-coloring problem
bool graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // If all vertices are assigned a color then return true
    if (v == V) {
        return true;
    }

    // Try different colors for vertex v
    for (int c = 1; c <= m; c++) {
        // Check if assignment of color c to vertex v is possible
        if (isSafe(v, graph, color, c)) {
            color[v] = c; // Assign color c to vertex v

            // Recur to assign colors to the rest of the vertices
            if (graphColoringUtil(graph, m, color, v + 1)) {
                return true;
            }

            // If assigning color c doesn't lead to a solution then remove it
            color[v] = 0; 
        }
    }
    return false;
}

// This function solves the m-coloring problem using backtracking
bool graphColoring(int graph[V][V], int m) {
    int color[V];
    for (int i = 0; i < V; i++) {
        color[i] = 0; // Initialize all vertices as unassigned
    }

    // Start the recursive function to color the graph
    return graphColoringUtil(graph, m, color, 0);
}

// A utility function to print the color assignment
void printSolution(int color[]) {
    printf("Solution of the graph coloring is:\n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d ---> Color %d\n", i, color[i]);
    }
}

int main() {
    // Example graph represented as an adjacency matrix
    int graph[V][V] = {
        {0, 1, 1, 1, 0}, // Vertex 0
        {1, 0, 0, 1, 1}, // Vertex 1
        {1, 0, 0, 1, 1}, // Vertex 2
        {1, 1, 1, 0, 0}, // Vertex 3
        {0, 1, 1, 0, 0}  // Vertex 4
    };

    int m = 3; // Number of colors
    if (graphColoring(graph, m)) {
        printf("Solution exists with %d colors.\n", m);
    } else {
        printf("Solution does not exist with %d colors.\n", m);
    }

    return 0;
}