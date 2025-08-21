//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define the number of vertices in the graph
#define NUM_VERTICES 4

// Define the number of colors
#define NUM_COLORS 3

// Create the adjacency matrix
int adj_matrix[NUM_VERTICES][NUM_VERTICES] = {
    {0, 1, 1, 0},
    {1, 0, 1, 1},
    {1, 1, 0, 1},
    {0, 1, 1, 0}
};

// Create a function to check if the graph is colored properly
int is_graph_colored_properly(int colors[]) {
    // Iterate over all the vertices
    for (int i = 0; i < NUM_VERTICES; i++) {
        // Iterate over all the adjacent vertices
        for (int j = 0; j < NUM_VERTICES; j++) {
            // If two adjacent vertices have the same color, return 0
            if (adj_matrix[i][j] == 1 && colors[i] == colors[j]) {
                return 0;
            }
        }
    }

    // If no adjacent vertices have the same color, return 1
    return 1;
}

// Create a function to find all the solutions to the graph coloring problem
void find_all_solutions(int colors[], int color_index) {
    // If we have colored all the vertices, check if the graph is colored properly
    if (color_index == NUM_VERTICES) {
        if (is_graph_colored_properly(colors)) {
            // If the graph is colored properly, print the solution
            for (int i = 0; i < NUM_VERTICES; i++) {
                printf("%d ", colors[i]);
            }
            printf("\n");
        }
        return;
    }

    // Try all possible colors for the current vertex
    for (int i = 0; i < NUM_COLORS; i++) {
        // If the current color is not used by any adjacent vertex, assign it to the current vertex
        if (is_color_available(colors, color_index, i)) {
            colors[color_index] = i;
            // Recursively find all the solutions for the remaining vertices
            find_all_solutions(colors, color_index + 1);
        }
    }
}

// Create a function to check if a color is available for a vertex
int is_color_available(int colors[], int vertex_index, int color) {
    // Iterate over all the adjacent vertices
    for (int i = 0; i < NUM_VERTICES; i++) {
        // If an adjacent vertex has the same color, return 0
        if (adj_matrix[vertex_index][i] == 1 && colors[i] == color) {
            return 0;
        }
    }

    // If no adjacent vertex has the same color, return 1
    return 1;
}

// Main function
int main() {
    // Create an array to store the colors of the vertices
    int colors[NUM_VERTICES];

    // Initialize the colors of all the vertices to -1
    for (int i = 0; i < NUM_VERTICES; i++) {
        colors[i] = -1;
    }

    // Find all the solutions to the graph coloring problem
    find_all_solutions(colors, 0);

    return 0;
}