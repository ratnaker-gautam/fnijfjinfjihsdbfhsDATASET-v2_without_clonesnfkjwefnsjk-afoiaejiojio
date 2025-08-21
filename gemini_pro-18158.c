//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

#define MAX_NODES 100
#define MAX_COLORS 10

// Adjacency matrix for the graph
int adj_matrix[MAX_NODES][MAX_NODES] = {
    {0, 1, 0, 0, 0},
    {1, 0, 1, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 1, 0, 1},
    {0, 0, 0, 1, 0},
};

// Number of nodes in the graph
int num_nodes = 5;

// Number of colors to use
int num_colors = 3;

// Array to store the color assigned to each node
int node_colors[MAX_NODES];

// Function to check if a color is valid for a given node
bool is_valid_color(int node, int color) {
    // Loop through all the adjacent nodes
    for (int i = 0; i < num_nodes; i++) {
        // If the adjacent node has the same color, return false
        if (adj_matrix[node][i] == 1 && node_colors[i] == color) {
            return false;
        }
    }

    // Otherwise, return true
    return true;
}

// Function to color the graph using a greedy algorithm
void color_graph() {
    // Loop through all the nodes
    for (int i = 0; i < num_nodes; i++) {
        // Check each color in increasing order
        for (int j = 0; j < num_colors; j++) {
            // If the color is valid, assign it to the node
            if (is_valid_color(i, j)) {
                node_colors[i] = j;
                break;
            }
        }
    }
}

// Function to print the coloring of the graph
void print_coloring() {
    // Loop through all the nodes
    for (int i = 0; i < num_nodes; i++) {
        // Print the color assigned to the node
        printf("Node %d: Color %d\n", i, node_colors[i]);
    }
}

// Main function
int main() {
    // Color the graph
    color_graph();

    // Print the coloring of the graph
    print_coloring();

    return 0;
}