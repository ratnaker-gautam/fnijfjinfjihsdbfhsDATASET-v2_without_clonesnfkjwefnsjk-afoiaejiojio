//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define V 5  // Number of vertices.

/* A utility function to print the color assignment */
void printSolution(int color[]) {
    printf("Coloring of graph:\n");
    for (int i = 0; i < V; i++) {
        // Representing colors with elements from nature
        switch (color[i]) {
            case 0: printf("Vertex %d: 🌼 Sunflower\n", i); break;   // Yellow
            case 1: printf("Vertex %d: 🍇 Grape\n", i); break;      // Purple
            case 2: printf("Vertex %d: 🍃 Leaf\n", i); break;       // Green
            case 3: printf("Vertex %d: 🌊 Ocean\n", i); break;      // Blue
            case 4: printf("Vertex %d: 🌈 Rainbow\n", i); break;    // Rainbow
            default: printf("Vertex %d: 😅 Undefined\n", i);
        }
    }
}

/* A function to check if the current color assignment is safe for vertex v */
int isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        // Check for adjacent vertices
        if (graph[v][i] && color[i] == c) {
            return 0;  // Not safe
        }
    }
    return 1;  // Safe
}

/* A recursive function to solve graph coloring problem */
int graphColorUtil(int graph[V][V], int m, int color[], int v) {
    if (v == V) {
        return 1;  // All vertices are assigned a color
    }

    // Try different colors
    for (int c = 0; c < m; c++) {
        if (isSafe(graph, color, v, c)) {
            color[v] = c;  // Assign color

            // Recur to assign colors to the rest
            if (graphColorUtil(graph, m, color, v + 1)) {
                return 1;
            }

            // If no color can be assigned, reset and try the next color
            color[v] = -1;
        }
    }
    return 0;  // Backtrack
}

/* The main function that solves the Graph Coloring problem */
void graphColoring(int graph[V][V], int m) {
    int color[V];
    for (int i = 0; i < V; i++) {
        color[i] = -1;  // Initialize all vertices as uncolored
    }

    if (graphColorUtil(graph, m, color, 0) == 0) {
        printf("Solution does not exist.\n");
        return;
    }

    printSolution(color);
}

/* Driver program to test the above functions */
int main() {
    // Adjacency matrix representation of the graph
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 0},
        {1, 1, 1, 0, 1},
        {0, 1, 0, 1, 0}
    };

    int m = 5;  // Maximum number of colors

    graphColoring(graph, m);  // Function call to color the graph
    return 0;
}