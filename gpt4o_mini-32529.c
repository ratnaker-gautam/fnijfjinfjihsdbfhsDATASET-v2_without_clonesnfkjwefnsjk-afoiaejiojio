//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define V 5 // Number of vertices in the graph

void printSolution(int color[]);

int isSafe(int v, int graph[V][V], int color[], int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return 0; // Not safe to color
        }
    }
    return 1; // Safe to color
}

int graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    if (v == V) {
        return 1; // All vertices have been colored
    }
    
    for (int c = 1; c <= m; c++) {
        if (isSafe(v, graph, color, c)) {
            color[v] = c; // Assign color

            if (graphColoringUtil(graph, m, color, v + 1)) {
                return 1; // If successful, return true
            }

            color[v] = 0; // Backtrack
        }
    }
    return 0; // No solution found
}

void graphColoring(int graph[V][V], int m) {
    int color[V];
    for (int i = 0; i < V; i++) {
        color[i] = 0; // Initialize all vertices as uncolored
    }

    if (graphColoringUtil(graph, m, color, 0)) {
        printSolution(color);
    } else {
        printf("No solution exists\n");
    }
}

void printSolution(int color[]) {
    printf("Solution exists: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d ---> Color %d\n", i, color[i]);
    }
}

int main() {
    // Create a sample graph
    int graph[V][V] = {
        {0, 1, 1, 1, 0}, // Vertex 0
        {1, 0, 0, 1, 1}, // Vertex 1
        {1, 0, 0, 1, 0}, // Vertex 2
        {1, 1, 1, 0, 1}, // Vertex 3
        {0, 1, 0, 1, 0}  // Vertex 4
    };

    int m = 3; // Number of colors
    graphColoring(graph, m);

    return 0;
}