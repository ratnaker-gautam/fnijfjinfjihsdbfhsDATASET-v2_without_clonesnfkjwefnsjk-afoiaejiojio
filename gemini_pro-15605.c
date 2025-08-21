//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: complex
#include <stdio.h>
#include <stdlib.h>

// Define the number of nodes and colors
#define NUM_NODES 5
#define NUM_COLORS 3

// Define the adjacency matrix
int adj_matrix[NUM_NODES][NUM_NODES] = {
    {0, 1, 0, 0, 1},
    {1, 0, 1, 1, 0},
    {0, 1, 0, 1, 0},
    {0, 1, 1, 0, 1},
    {1, 0, 0, 1, 0}
};

// Define the color array
int colors[NUM_NODES];

// Function to check if a given node is safe to color with a given color
int is_safe(int node, int color) {
    // Loop through all the adjacent nodes of the given node
    for (int i = 0; i < NUM_NODES; i++) {
        // If the adjacent node is colored with the given color, return false
        if (adj_matrix[node][i] == 1 && colors[i] == color) {
            return 0;
        }
    }

    // If no adjacent node is colored with the given color, return true
    return 1;
}

// Recursive function to solve the graph coloring problem
int graph_coloring(int node) {
    // If all the nodes have been colored, return true
    if (node == NUM_NODES) {
        return 1;
    }

    // Try all the colors for the current node
    for (int i = 0; i < NUM_COLORS; i++) {
        // If the current color is safe for the current node, assign it to the node
        if (is_safe(node, i)) {
            colors[node] = i;

            // Recursively call the graph_coloring function for the next node
            if (graph_coloring(node + 1)) {
                return 1;
            }

            // If the recursive call returns false, reset the color of the current node
            colors[node] = -1;
        }
    }

    // If no color is safe for the current node, return false
    return 0;
}

// Main function to print the result
int main() {
    // Initialize the color array with -1 (indicating that no color has been assigned yet)
    for (int i = 0; i < NUM_NODES; i++) {
        colors[i] = -1;
    }

    // Solve the graph coloring problem
    if (graph_coloring(0)) {
        // Print the colors of the nodes
        printf("The following coloring is valid:\n");
        for (int i = 0; i < NUM_NODES; i++) {
            printf("Node %d: Color %d\n", i + 1, colors[i] + 1);
        }
    } else {
        // If the graph cannot be colored, print an error message
        printf("The graph cannot be colored with the given number of colors.\n");
    }

    return 0;
}