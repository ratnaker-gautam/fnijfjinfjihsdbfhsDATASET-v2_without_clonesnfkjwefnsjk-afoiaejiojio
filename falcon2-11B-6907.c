//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

// Define the graph structure using an adjacency matrix
int graph[5][5];

int main()
{
    int vertices = 5;
    int colors[5] = {0, 0, 0, 0, 0}; // Initialize color vector
    int i, j;

    // Populate the adjacency matrix
    for (i = 0; i < vertices; i++) {
        for (j = 0; j < vertices; j++) {
            if (i!= j && graph[i][j] == 1) {
                colors[i] = 1;
                colors[j] = 1;
            }
        }
    }

    // Print the adjacency matrix and the color vector
    for (i = 0; i < vertices; i++) {
        printf("Vertex %d: ", i);
        for (j = 0; j < vertices; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
    for (i = 0; i < vertices; i++) {
        printf("Color %d: ", i);
        for (j = 0; j < vertices; j++) {
            printf("%d ", colors[i]);
        }
        printf("\n");
    }

    // Check if there is a valid coloring
    for (i = 0; i < vertices; i++) {
        for (j = 0; j < vertices; j++) {
            if (colors[i] == colors[j]) {
                printf("Invalid coloring: vertices %d and %d have the same color.\n", i, j);
                return 1;
            }
        }
    }

    // If there is no invalid coloring, print "Valid coloring"
    printf("Valid coloring.\n");

    return 0;
}