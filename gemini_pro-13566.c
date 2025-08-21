//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_VERTICES 5
#define NUM_COLORS 3

// Graph represented as an adjacency matrix
int graph[NUM_VERTICES][NUM_VERTICES] = {
    {0, 1, 1, 0, 0},
    {1, 0, 1, 1, 0},
    {1, 1, 0, 1, 1},
    {0, 1, 1, 0, 1},
    {0, 0, 1, 1, 0}
};

// Colors assigned to each vertex
int colors[NUM_VERTICES];

// Function to check if a color is safe to assign to a vertex
int is_safe(int vertex, int color) {
    for (int i = 0; i < NUM_VERTICES; i++) {
        if (graph[vertex][i] && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

// Recursive function to find a valid coloring for the graph
int graph_coloring(int vertex) {
    if (vertex == NUM_VERTICES) {
        return 1;
    }

    for (int color = 1; color <= NUM_COLORS; color++) {
        if (is_safe(vertex, color)) {
            colors[vertex] = color;
            if (graph_coloring(vertex + 1)) {
                return 1;
            }
            colors[vertex] = 0;
        }
    }

    return 0;
}

int main() {
    srand(time(NULL));

    // Initialize colors to 0 (indicating no color assigned)
    for (int i = 0; i < NUM_VERTICES; i++) {
        colors[i] = 0;
    }

    if (graph_coloring(0)) {
        printf("Valid coloring found:\n");
        for (int i = 0; i < NUM_VERTICES; i++) {
            printf("Vertex %d: Color %d\n", i + 1, colors[i]);
        }
    } else {
        printf("No valid coloring found.\n");
    }

    return 0;
}