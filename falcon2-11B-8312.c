//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of vertices in the graph
#define V 6

// Define the adjacency matrix of the graph
int graph[V][V] = {
    {0, 1, 1, 1, 1, 0},
    {1, 0, 1, 0, 1, 1},
    {1, 1, 0, 1, 0, 0},
    {1, 0, 1, 0, 1, 0},
    {1, 1, 0, 1, 0, 1},
    {0, 1, 0, 0, 1, 0}
};

// Function to check if a given coloring is valid
int isValidColoring(int color[]) {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j] == 1 && color[i] == color[j]) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to perform the graph coloring algorithm
void graphColoring() {
    int color[V];
    int i;

    // Initialize the color array with -1
    for (i = 0; i < V; i++) {
        color[i] = -1;
    }

    // Start with the first vertex and assign a color to it
    int colorIndex = 0;
    color[0] = colorIndex;

    // Assign colors to the remaining vertices
    for (i = 1; i < V; i++) {
        int valid = 1;
        for (int j = 0; j < V; j++) {
            if (graph[i][j] == 1 && color[j] == color[i]) {
                valid = 0;
                break;
            }
        }
        if (valid) {
            color[i] = colorIndex;
            colorIndex++;
        }
    }

    // Print the resulting coloring
    printf("Coloring: ");
    for (i = 0; i < V; i++) {
        printf("%d ", color[i]);
    }
    printf("\n");
}

int main() {
    graphColoring();
    return 0;
}