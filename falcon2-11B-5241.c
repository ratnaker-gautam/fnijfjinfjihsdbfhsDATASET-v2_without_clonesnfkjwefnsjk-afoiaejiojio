//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: funny
#include <stdio.h>
#include <stdlib.h>

// Function to check if a given graph is 2-colorable
int is_2_colorable(int graph[100][100]) {
    int visited[100] = {0};

    // Check if the graph has any vertices
    if (graph[0][0] == 0) {
        return 0;
    }

    // Check if the graph is empty
    if (graph[100][100] == 0) {
        return 1;
    }

    // Iterate through all vertices
    for (int i = 0; i < 100; i++) {
        if (visited[i] == 0) {
            // Iterate through all edges
            for (int j = 0; j < 100; j++) {
                if (graph[i][j] == 1 && visited[j] == 0) {
                    // If an edge is found, color it red
                    visited[j] = 1;
                    // Recursively check if the rest of the graph is 2-colorable
                    if (is_2_colorable(graph) == 1) {
                        // If the rest of the graph is 2-colorable, return 1
                        return 1;
                    }
                    // If the rest of the graph is not 2-colorable, color the edge blue and continue
                    visited[i] = 0;
                }
            }
        }
    }

    // If the graph is not 2-colorable, return 0
    return 0;
}

// Function to print the graph
void print_graph(int graph[100][100]) {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Create a 2D array to represent the graph
    int graph[100][100] = {
        {0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 1, 0, 0, 0, 0, 0, 0},
        {1, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1},
        {0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0}
    };

    // Check if the graph is 2-colorable
    if (is_2_colorable(graph) == 1) {
        printf("The graph is 2-colorable.\n");
    } else {
        printf("The graph is not 2-colorable.\n");
    }

    // Print the graph
    print_graph(graph);

    return 0;
}