//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>

#define N 5

// Graph Coloring
int graph[N][N] = {
    {0, 1, 1, 1, 0},
    {1, 0, 1, 0, 1},
    {1, 1, 0, 1, 1},
    {1, 0, 1, 0, 1},
    {0, 1, 1, 1, 0}
};

// Available colors
int colors[N] = {0, 1, 2, 3, 4};

// Color assignment
int assignment[N];

// Function to check if the color assignment is valid
int is_valid(int color, int node) {
    for (int i = 0; i < N; i++) {
        if (graph[node][i] && assignment[i] == color) {
            return 0;
        }
    }
    return 1;
}

// Recursive function to solve the graph coloring problem
void graph_color(int node) {
    if (node == N) {
        // Base case: all nodes have been colored
        printf("Solution: ");
        for (int i = 0; i < N; i++) {
            printf("%d ", assignment[i]);
        }
        printf("\n");
        return;
    }

    // Try all possible colors for the current node
    for (int c = 0; c < N; c++) {
        if (is_valid(colors[c], node)) {
            // Assign the color to the current node
            assignment[node] = colors[c];

            // Recursively solve the graph coloring problem for the next node
            graph_color(node + 1);

            // Backtrack: unassign the color from the current node
            assignment[node] = 0;
        }
    }
}

// Main function
int main() {
    // Solve the graph coloring problem
    graph_color(0);

    return 0;
}