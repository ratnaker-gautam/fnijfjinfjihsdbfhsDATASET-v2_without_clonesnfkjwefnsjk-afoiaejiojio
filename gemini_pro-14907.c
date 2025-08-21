//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Number of nodes in the graph
#define N 5

// Number of colors
#define C 3

// Adjacency matrix
int adj[N][N] = {
    {0, 1, 1, 1, 0},
    {1, 0, 1, 0, 1},
    {1, 1, 0, 1, 1},
    {1, 0, 1, 0, 1},
    {0, 1, 1, 1, 0}
};

// Colors assigned to nodes
int colors[N];

// Function to check if a color is safe to assign to a node
int is_safe(int node, int color) {
    for (int i = 0; i < N; i++) {
        if (adj[node][i] && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

// Function to solve the graph coloring problem
int graph_coloring(int node) {
    // If all nodes have been colored, return true
    if (node == N) {
        return 1;
    }

    // Try all colors for the current node
    for (int i = 1; i <= C; i++) {
        // Check if the color is safe to assign
        if (is_safe(node, i)) {
            // Assign the color to the current node
            colors[node] = i;

            // Recursively solve the coloring problem for the remaining nodes
            if (graph_coloring(node + 1)) {
                return 1;
            }

            // If the coloring failed, reset the color of the current node
            colors[node] = 0;
        }
    }

    // If no color is safe to assign, return false
    return 0;
}

// Main function
int main() {
    // Solve the graph coloring problem
    if (graph_coloring(0)) {
        // Print the colors assigned to the nodes
        for (int i = 0; i < N; i++) {
            printf("Node %d: %d\n", i, colors[i]);
        }
    } else {
        printf("Graph coloring is not possible\n");
    }

    return 0;
}