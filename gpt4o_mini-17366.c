//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 5 // Number of vertices in the graph
#define MAX_COLORS 5 // Maximum colors to use

// Function prototypes
void printSolution(int color[]);
bool isSafe(int v, int graph[V][V], int color[], int c);
bool graphColoringUtil(int graph[V][V], int m, int color[], int v);
void colorTheGraph(int graph[V][V], int m);

// The grand entrance of the graph
int main() {
    // Welcome to the whimsical world of Graph Coloring!
    printf("Welcome to the Magical Realm of Graph Coloring!\n");
    printf("Prepare yourself for a vibrant adventure through vertices and colors!\n");

    // Adjacency matrix representation of a graph. Because who's not friends with edges?
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 1},
        {1, 1, 1, 0, 1},
        {0, 1, 1, 1, 0}
    };

    // Number of colors (for the fashionably colorful vertices)
    int m = 3;

    // Let the color fest begin!
    colorTheGraph(graph, m);

    return 0;
}

// Color the graph with a given number of colors
void colorTheGraph(int graph[V][V], int m) {
    int color[V];
    for (int i = 0; i < V; i++) {
        color[i] = 0; // Initialize everyone's color to zero
    }

    // Time to get our hands dirty with some algorithmic magic
    if (graphColoringUtil(graph, m, color, 0)) {
        printf("Graph Coloring Possible! Behold the colors:\n");
        printSolution(color);
    } else {
        printf("Alas! No color combination can satisfy this graph. Send for the paintbrush!\n");
    }
}

// Utility to check if the color can be assigned
bool isSafe(int v, int graph[V][V], int color[], int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            // Oops! Looks like they can't share colors!
            return false;
        }
    }
    return true;
}

// The recursive function that attempts to color the graph
bool graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // All vertices are colored! Hooray!
    if (v == V) {
        return true;
    }

    // Try different colors for the current vertex
    for (int c = 1; c <= m; c++) {
        // Check if this color can be assigned
        if (isSafe(v, graph, color, c)) {
            color[v] = c; // Assign color

            // Recursively try to color the rest of the graph
            if (graphColoringUtil(graph, m, color, v + 1)) {
                return true;
            }

            // Backtrack! It seems like this color doesn't suit after all.
            color[v] = 0;
        }
    }
    return false; // No color can be assigned
}

// Print the final color arrangement
void printSolution(int color[]) {
    printf("Vertex Color Assignment:\n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d ---> Color %d\n", i, color[i]);
    }
}