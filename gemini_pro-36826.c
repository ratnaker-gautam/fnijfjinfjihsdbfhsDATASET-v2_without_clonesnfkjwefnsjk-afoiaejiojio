//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define NUM_COLORS 5
#define NUM_NODES 10

// Graph represented as adjacency matrix
int graph[NUM_NODES][NUM_NODES];

// Colors assigned to each node
int colors[NUM_NODES];

// Function to check if a color can be assigned to a node without violating constraints
int is_safe(int node, int color) {
    for (int i = 0; i < NUM_NODES; i++) {
        if (graph[node][i] && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

// Function to perform backtracking to find a valid coloring for the graph
int graph_coloring(int node) {
    // Base case: All nodes have been colored
    if (node == NUM_NODES) {
        return 1;
    }

    // Try all possible colors for the current node
    for (int color = 1; color <= NUM_COLORS; color++) {
        // Check if the color is safe to assign to the node
        if (is_safe(node, color)) {
            // Assign the color to the node and recursively color the remaining nodes
            colors[node] = color;
            if (graph_coloring(node + 1)) {
                return 1;
            }
            // If the recursive call fails, reset the color of the node
            colors[node] = 0;
        }
    }

    // If no safe color can be found for the current node, return 0 to indicate failure
    return 0;
}

// Function to print the colored graph
void print_coloring() {
    printf("Node\tColor\n");
    for (int i = 0; i < NUM_NODES; i++) {
        printf("%d\t%d\n", i, colors[i]);
    }
}

int main() {
    // Initialize the graph with random values
    srand(time(NULL));
    for (int i = 0; i < NUM_NODES; i++) {
        for (int j = 0; j < NUM_NODES; j++) {
            graph[i][j] = rand() % 2;
        }
    }

    // Print the original graph
    printf("Original graph:\n");
    for (int i = 0; i < NUM_NODES; i++) {
        for (int j = 0; j < NUM_NODES; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }

    // Perform graph coloring and print the result
    if (graph_coloring(0)) {
        printf("\nGraph coloring successful:\n");
        print_coloring();
    } else {
        printf("\nGraph coloring not possible.\n");
    }

    return 0;
}