//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5  // Number of vertices
#define K 3  // Number of colors

int graph[N][N];  // Adjacency matrix
int colors[N];    // Color assigned to each vertex (0 means uncolored)

// Function to check if a vertex can be colored with the given color
int is_safe(int v, int color) {
    for (int i = 0; i < N; i++) {
        if (graph[v][i] && colors[i] == color) {
            return 0;
        }
    }
    return 1;
}

// Function to find a valid coloring for the graph
int graph_coloring(int v) {
    if (v == N) {  // Base case: all vertices are colored
        return 1;
    }

    // Try all possible colors for the current vertex
    for (int color = 1; color <= K; color++) {
        // Check if the color is safe for the current vertex
        if (is_safe(v, color)) {
            colors[v] = color;

            // Recursively check if the remaining vertices can be colored
            if (graph_coloring(v + 1)) {
                return 1;
            }

            // If the remaining vertices cannot be colored, reset the color of the current vertex
            colors[v] = 0;
        }
    }

    return 0;  // No valid coloring found
}

// Function to generate a random graph
void generate_graph() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random adjacency matrix
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            graph[i][j] = rand() % 2;
        }
    }

    // Make sure the graph is connected (i.e., there is a path between every pair of vertices)
    for (int i = 0; i < N; i++) {
        if (graph[i][i] == 0) {
            graph[i][i] = 1;
            for (int j = 0; j < N; j++) {
                if (i != j && graph[i][j] == 0) {
                    graph[i][j] = 1;
                    graph[j][i] = 1;
                }
            }
        }
    }
}

// Main function
int main() {
    // Generate a random graph
    generate_graph();

    // Print the adjacency matrix
    printf("Adjacency matrix:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }

    // Color the graph
    if (graph_coloring(0)) {
        // Print the coloring
        printf("Valid coloring:\n");
        for (int i = 0; i < N; i++) {
            printf("%d ", colors[i]);
        }
        printf("\n");
    } else {
        printf("No valid coloring found.\n");
    }

    return 0;
}