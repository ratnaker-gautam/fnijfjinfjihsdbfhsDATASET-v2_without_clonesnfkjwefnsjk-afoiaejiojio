//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 10

// Define our funky color. It's like the rainbow, but just a tad less colorful.
const char *colors[] = {"Red", "Green", "Blue", "Yellow", "Brown", "Purple", "Pink", "Orange", "Cyan", "Magenta"};

// Prototypes
void printGraph(int graph[MAX_VERTICES][MAX_VERTICES], int vertices);
bool isSafe(int graph[MAX_VERTICES][MAX_VERTICES], int v, int color[], int c, int vertices);
bool graphColorUtil(int graph[MAX_VERTICES][MAX_VERTICES], int m, int color[], int v, int vertices);
void graphColoring(int graph[MAX_VERTICES][MAX_VERTICES], int vertices, int m);

// Main function to start the hilarious adventure
int main() {
    // Party time! Let's prepare a town with some neighbors.
    int vertices = 5; // Let's keep the party small with 5 vertices
    int graph[MAX_VERTICES][MAX_VERTICES] = {
        {0, 1, 1, 1, 0},
        {1, 0, 1, 0, 1},
        {1, 1, 0, 1, 0},
        {1, 0, 1, 0, 1},
        {0, 1, 0, 1, 0}
    }; // Yeah, these are our funky neighbors (like a wacky sitcom!)

    printf("Let the color party begin! Here's our wild neighbor graph:\n");
    printGraph(graph, vertices);

    int m = 3; // We can have up to 3 colors, because more than that would be just too radical.
    graphColoring(graph, vertices, m);

    return 0;
}

// Function to print the graph (like putting it on a stage for a comedy show)
void printGraph(int graph[MAX_VERTICES][MAX_VERTICES], int vertices) {
    for (int i = 0; i < vertices; i++) {
        printf("Neighbors of Vertex %d: ", i);
        for (int j = 0; j < vertices; j++) {
            if (graph[i][j]) {
                printf("%d ", j);
            }
        }
        printf("\n");
    }
}

// Check if current color assignment is safe
bool isSafe(int graph[MAX_VERTICES][MAX_VERTICES], int v, int color[], int c, int vertices) {
    for (int i = 0; i < vertices; i++) {
        if (graph[v][i] && color[i] == c) { // If neighbor has the same color, it's not safe (total coloring faux pas)
            return false;
        }
    }
    return true;
}

// Recursive utility function to solve the problem (like a game of hide and seek)
bool graphColorUtil(int graph[MAX_VERTICES][MAX_VERTICES], int m, int color[], int v, int vertices) {
    if (v == vertices) { // All vertices are assigned a color (like finally getting ready for the party!)
        return true;
    }

    for (int c = 0; c < m; c++) {
        // Try coloring this vertex
        if (isSafe(graph, v, color, c, vertices)) {
            color[v] = c; // Assign color
            // Print the color we just applied (like a dramatic reveal)
            printf("Vertex %d colored with %s.\n", v, colors[c]);

            // Recur to color the rest of the vertices
            if (graphColorUtil(graph, m, color, v + 1, vertices)) {
                return true;
            }

            // If no solution was found, reset the color (oops moment!)
            color[v] = -1; // Reset color
            printf("Backtracking on Vertex %d from color %s.\n", v, colors[c]);
        }
    }
    return false; // No color was successful, the party's over before it began.
}

// The main coloring function to be called
void graphColoring(int graph[MAX_VERTICES][MAX_VERTICES], int vertices, int m) {
    int *color = (int *)malloc(vertices * sizeof(int));

    // Initialize colors
    for (int i = 0; i < vertices; i++) {
        color[i] = -1; // Color not assigned yet, we’re playing hard to get!
    }

    // Start the coloring process
    if (graphColorUtil(graph, m, color, 0, vertices)) {
        printf("Yay! Coloring completed with %d colors.\n", m);
    } else {
        printf("Alas! We couldn't color the graph with %d colors. Time for a new approach! 😢\n", m);
    }

    // Let’s clean up after the party
    free(color);
}