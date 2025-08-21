//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define V 5 // Number of vertices

void printSolution(int color[]);

// A utility function to check whether the current color assignment
// is safe for vertex v
int isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

// A recursive function to solve the m-coloring problem
int graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    if (v == V) {
        printSolution(color);
        return 1; // Returning true as the solution is found
    }

    for (int c = 1; c <= m; c++) {
        if (isSafe(graph, color, v, c)) {
            color[v] = c;

            if (graphColoringUtil(graph, m, color, v + 1)) {
                return 1; // Return true if solution is found
            }

            color[v] = 0; // Backtrack
        }
    }
    return 0; // No solution found
}

// The main function that solves the m-coloring problem using the
// backtracking approach
int graphColoring(int graph[V][V], int m) {
    int color[V];
    for (int i = 0; i < V; i++) {
        color[i] = 0;
    }

    if (graphColoringUtil(graph, m, color, 0) == 0) {
        printf("Solution does not exist\n");
        return 0;
    }

    return 1;
}

// Utility function to print the color assignment
void printSolution(int color[]) {
    printf("Solution exists: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d --- Color %d\n", i + 1, color[i]);
    }
}

// Driver program to test the above functions
int main() {
    // The graph computed as an adjacency matrix
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 0},
        {1, 1, 1, 0, 1},
        {0, 1, 0, 1, 0}
    };

    int m = 3; // Number of colors
    graphColoring(graph, m);

    return 0;
}