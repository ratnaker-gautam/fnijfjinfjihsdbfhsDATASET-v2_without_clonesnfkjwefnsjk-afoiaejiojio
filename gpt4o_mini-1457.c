//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 5 // Number of vertices
#define COLOR_NUM 3 // Number of colors to use

// Function to print the solution
void printSolution(int color[]) {
    printf("This is how the rainbow should look for our graph:\n");
    for (int i = 0; i < V; i++) {
        printf("Vertex %d has been painted with color %d\n", i, color[i]);
    }
}

// Check if the current color assignment is safe for vertex v
bool isSafe(int v, int graph[V][V], int color[], int c) {
    for (int i = 0; i < V; i++) {
        // If there's a connection and the same color is assigned, it's a problem!
        if (graph[v][i] == 1 && color[i] == c) {
            printf("Oops! Vertex %d hates color %d, it's turning into a drama queen!\n", v, c);
            return false;
        }
    }
    return true;
}

// A recursive function to solve the m-coloring problem
bool graphColorUtil(int graph[V][V], int m, int color[], int v) {
    // If we've colored all vertices, hip hip hooray!
    if (v == V) {
        printSolution(color);
        return true;
    }

    // Try different colors for vertex v
    for (int c = 1; c <= m; c++) {
        printf("Trying to paint vertex %d with color %d...\n", v, c);
        // Check if assignment of color c is safe
        if (isSafe(v, graph, color, c)) {
            color[v] = c;
            printf("Success! Vertex %d is now fabulous with color %d!\n", v, c);
            if (graphColorUtil(graph, m, color, v + 1)) {
                return true;
            }
            printf("Alas, painting vertex %d with color %d did not work out. Let's try something different!\n", v, c);
            color[v] = 0; // Backtrack
        }
    }
    return false;
}

// Function that solves the m-coloring problem using graphColorUtil
bool graphColor(int graph[V][V], int m) {
    // Initialize all vertices as uncolored (0)
    int color[V];
    for (int i = 0; i < V; i++) {
        color[i] = 0;
    }
    
    // Call the recursive function
    if (!graphColorUtil(graph, m, color, 0)) {
        printf("There's no way to color this graph with %d colors. It's a conspiracy!\n", m);
        return false;
    }
    return true;
}

int main() {
    // Create a graph represented as an adjacency matrix
    int graph[V][V] = {
        {0, 1, 1, 1, 0}, // Vertex 0 is friends with 1, 2, 3
        {1, 0, 0, 1, 1}, // Vertex 1 is friends with 0, 3, 4
        {1, 0, 0, 0, 1}, // Vertex 2 is friends with 0, 4
        {1, 1, 0, 0, 1}, // Vertex 3 is friends with 0, 1, 4
        {0, 1, 1, 1, 0}  // Vertex 4 is friends with 1, 2, 3
    };

    printf("Welcome to the Graph Coloring Spectacular!\n");
    printf("Using %d colors is the plan!\n", COLOR_NUM);

    // Start coloring the graph
    if (!graphColor(graph, COLOR_NUM)) {
        printf("Looks like we've hit a wall, folks. The graph just wouldn't cooperate!\n");
    } else {
        printf("And there we have it! The graph is now less stressed with beautiful colors!\n");
    }

    return 0;
}