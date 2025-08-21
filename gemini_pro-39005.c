//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// The number of colors to use
#define NUM_COLORS 3

// The number of nodes in the graph
#define NUM_NODES 10

// The adjacency matrix for the graph
int adj_matrix[NUM_NODES][NUM_NODES];

// The colors assigned to each node
int colors[NUM_NODES];

// A flag to indicate whether the graph is colored
bool colored = false;

// A function to check if a node is safe to color with a given color
bool is_safe(int node, int color) {
    for (int i = 0; i < NUM_NODES; i++) {
        if (adj_matrix[node][i] == 1 && colors[i] == color) {
            return false;
        }
    }
    return true;
}

// A recursive function to color the graph
bool color_graph(int node) {
    // If all nodes have been colored, return true
    if (node == NUM_NODES) {
        return true;
    }

    // Try all possible colors for the current node
    for (int i = 0; i < NUM_COLORS; i++) {
        // If the current color is safe, assign it to the node
        if (is_safe(node, i)) {
            colors[node] = i;

            // Recursively color the remaining nodes
            if (color_graph(node + 1)) {
                return true;
            }

            // If the recursive call fails, unassign the current color from the node
            colors[node] = -1;
        }
    }

    // If no safe color can be found for the current node, return false
    return false;
}

// A function to print the colors assigned to each node
void print_colors() {
    printf("Colors assigned to each node:\n");
    for (int i = 0; i < NUM_NODES; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");
}

int main() {
    // Initialize the adjacency matrix
    for (int i = 0; i < NUM_NODES; i++) {
        for (int j = 0; j < NUM_NODES; j++) {
            adj_matrix[i][j] = 0;
        }
    }

    // Add edges to the graph
    adj_matrix[0][1] = 1;
    adj_matrix[0][2] = 1;
    adj_matrix[1][2] = 1;
    adj_matrix[1][3] = 1;
    adj_matrix[2][3] = 1;
    adj_matrix[3][4] = 1;
    adj_matrix[4][5] = 1;
    adj_matrix[5][6] = 1;
    adj_matrix[6][7] = 1;
    adj_matrix[7][8] = 1;
    adj_matrix[8][9] = 1;

    // Initialize the colors array
    for (int i = 0; i < NUM_NODES; i++) {
        colors[i] = -1;
    }

    // Color the graph
    if (color_graph(0)) {
        // If the graph was successfully colored, print the colors
        print_colors();
    } else {
        // If the graph could not be colored, print an error message
        printf("Graph could not be colored.\n");
    }

    return 0;
}