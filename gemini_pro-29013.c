//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the number of colors and vertices
#define NUM_COLORS 4
#define NUM_VERTICES 6

// Define the adjacency matrix for the graph
int adj_matrix[NUM_VERTICES][NUM_VERTICES] = {
    {0, 1, 0, 0, 1, 0},
    {1, 0, 1, 1, 0, 1},
    {0, 1, 0, 1, 0, 0},
    {0, 1, 1, 0, 1, 1},
    {1, 0, 0, 1, 0, 1},
    {0, 1, 0, 1, 1, 0}
};

// Define the array to store the colors of the vertices
int colors[NUM_VERTICES];

// Define the function to check if a coloring is valid
bool is_valid_coloring() {
    for (int i = 0; i < NUM_VERTICES; i++) {
        for (int j = i + 1; j < NUM_VERTICES; j++) {
            if (adj_matrix[i][j] == 1 && colors[i] == colors[j]) {
                return false;
            }
        }
    }
    return true;
}

// Define the function to color the graph
void color_graph() {
    // Initialize the colors of the vertices to -1 (uncolored)
    for (int i = 0; i < NUM_VERTICES; i++) {
        colors[i] = -1;
    }

    // Iterate over the vertices and color them
    for (int i = 0; i < NUM_VERTICES; i++) {
        // If the vertex is already colored, skip it
        if (colors[i] != -1) {
            continue;
        }

        // Try all possible colors for the vertex
        for (int c = 0; c < NUM_COLORS; c++) {
            // Check if the coloring is valid
            colors[i] = c;
            if (is_valid_coloring()) {
                // If the coloring is valid, break out of the loop
                break;
            }
        }
    }
}

// Define the function to print the colored graph
void print_colored_graph() {
    printf("The colored graph:\n");
    for (int i = 0; i < NUM_VERTICES; i++) {
        printf("Vertex %d: color %d\n", i, colors[i]);
    }
}

int main() {
    // Color the graph
    color_graph();

    // Print the colored graph
    print_colored_graph();

    return 0;
}