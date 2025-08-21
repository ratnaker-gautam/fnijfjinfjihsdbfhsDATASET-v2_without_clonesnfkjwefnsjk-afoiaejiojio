//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the number of colors and vertices
#define NUM_COLORS 3
#define NUM_VERTICES 4

// Define the adjacency matrix
int adj_matrix[NUM_VERTICES][NUM_VERTICES] = {
    {0, 1, 1, 0},
    {1, 0, 1, 1},
    {1, 1, 0, 1},
    {0, 1, 1, 0}
};

// Define the color array
int color_array[NUM_VERTICES];

// Function to check if a vertex can be colored with a given color
bool can_color(int vertex, int color) {
    for (int i = 0; i < NUM_VERTICES; i++) {
        if (adj_matrix[vertex][i] == 1 && color_array[i] == color) {
            return false;
        }
    }
    return true;
}

// Function to color a graph using backtracking
bool graph_coloring(int vertex) {
    // If all vertices have been colored, return true
    if (vertex == NUM_VERTICES) {
        return true;
    }

    // Try all possible colors for the current vertex
    for (int color = 0; color < NUM_COLORS; color++) {
        // If the current vertex can be colored with the current color, do so and recursively call the function for the next vertex
        if (can_color(vertex, color)) {
            color_array[vertex] = color;
            if (graph_coloring(vertex + 1)) {
                return true;
            }
        }
    }

    // If no color can be found for the current vertex, return false
    return false;
}

// Main function
int main() {
    // Initialize the color array to all zeros
    for (int i = 0; i < NUM_VERTICES; i++) {
        color_array[i] = 0;
    }

    // Check if the graph can be colored
    if (graph_coloring(0)) {
        // Print the color array
        for (int i = 0; i < NUM_VERTICES; i++) {
            printf("%d ", color_array[i]);
        }
        printf("\n");
    } else {
        printf("The graph cannot be colored.\n");
    }

    return 0;
}