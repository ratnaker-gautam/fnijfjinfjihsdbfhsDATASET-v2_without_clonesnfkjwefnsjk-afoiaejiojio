//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// The number of colors
#define NUM_COLORS 3

// The number of vertices
#define NUM_VERTICES 4

// Graph represented as an adjacency matrix
int graph[NUM_VERTICES][NUM_VERTICES] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
};

// Colors assigned to each vertex
int colors[NUM_VERTICES];

// Function to check if a vertex can be colored with a given color
bool can_color(int vertex, int color) {
    for (int i = 0; i < NUM_VERTICES; i++) {
        if (graph[vertex][i] == 1 && colors[i] == color) {
            return false;
        }
    }
    return true;
}

// Function to color a vertex with a given color
void color_vertex(int vertex, int color) {
    colors[vertex] = color;
}

// Function to check if the graph can be colored with the given number of colors
bool can_color_graph() {
    for (int vertex = 0; vertex < NUM_VERTICES; vertex++) {
        if (colors[vertex] == -1) {
            for (int color = 0; color < NUM_COLORS; color++) {
                if (can_color(vertex, color)) {
                    color_vertex(vertex, color);
                    if (can_color_graph()) {
                        return true;
                    }
                    color_vertex(vertex, -1); // Backtrack
                }
            }
            return false; // No color found for this vertex
        }
    }
    return true;
}

// Function to print the coloring of the graph
void print_coloring() {
    for (int vertex = 0; vertex < NUM_VERTICES; vertex++) {
        printf("Vertex %d: Color %d\n", vertex, colors[vertex]);
    }
}

int main() {
    // Initialize all colors to -1
    for (int i = 0; i < NUM_VERTICES; i++) {
        colors[i] = -1;
    }

    // Check if the graph can be colored with the given number of colors
    if (can_color_graph()) {
        printf("The graph can be colored with %d colors!\n", NUM_COLORS);
        print_coloring();
    } else {
        printf("The graph cannot be colored with %d colors.\n", NUM_COLORS);
    }

    return 0;
}