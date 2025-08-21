//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

// Define the number of vertices
#define V 4

// Define the number of colors
#define C 3

// Define the adjacency matrix
int adj[V][V] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
};

// Define the color array
int color[V];

// Function to check if the graph is safely colored
int isSafe(int v, int c) {
    for (int i = 0; i < V; i++) {
        if (adj[v][i] && color[i] == c) {
            return 0;
        }
    }
    return 1;
}

// Function to print the solution
void printSolution() {
    printf("The following is a valid coloring of the graph:\n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d is colored %d\n", i, color[i]);
    }
}

// Function to solve the graph coloring problem using backtracking
int graphColoring(int v) {
    if (v == V) {
        return 1;
    }

    for (int c = 1; c <= C; c++) {
        if (isSafe(v, c)) {
            color[v] = c;

            if (graphColoring(v + 1)) {
                return 1;
            }

            color[v] = 0;
        }
    }

    return 0;
}

int main() {
    // Check if the graph can be colored
    if (graphColoring(0)) {
        printSolution();
    } else {
        printf("The graph cannot be colored");
    }

    return 0;
}