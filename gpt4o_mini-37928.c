//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 10

// Function prototypes
void printSolution(int color[], int V);
int isSafe(int v, int graph[MAX_VERTICES][MAX_VERTICES], int color[], int c, int V);
int graphColoringUtil(int graph[MAX_VERTICES][MAX_VERTICES], int m, int color[], int vertex, int V);
int graphColoring(int graph[MAX_VERTICES][MAX_VERTICES], int m, int V);

int main() {
    printf("🌈 Welcome to the Graph Coloring Wonderland! 🌈\n");

    // Example graph (4 vertices, edges between some of them)
    int graph[MAX_VERTICES][MAX_VERTICES] = {
        {0, 1, 1, 1},
        {1, 0, 0, 1},
        {1, 0, 0, 1},
        {1, 1, 1, 0}
    };

    int m = 3; // Number of colors
    int V = 4; // Number of vertices

    printf("🎨 Attempting to color the graph with %d colors...\n", m);
    if (graphColoring(graph, m, V)) {
        printf("🌟 Coloring was successful! 🌟\n");
    } else {
        printf("😞 Sorry, coloring isn't possible with %d colors! 😞\n", m);
    }

    return 0;
}

// Function to print the solution
void printSolution(int color[], int V) {
    printf("✅ Vertex Color Assignment:\n");
    for (int i = 0; i < V; i++) {
        printf(" Vertex %d ---> Color %d\n", i+1, color[i]);
    }
}

// Check if the current color assignment is safe for vertex v
int isSafe(int v, int graph[MAX_VERTICES][MAX_VERTICES], int color[], int c, int V) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return 0; // Not safe as adjacent vertex has same color
        }
    }
    return 1; // Safe to color
}

// Recursive function to color the graph
int graphColoringUtil(int graph[MAX_VERTICES][MAX_VERTICES], int m, int color[], int vertex, int V) {
    if (vertex == V) {
        printSolution(color, V);
        return 1; // Successfully colored
    }

    // Try different colors for the vertex
    for (int c = 1; c <= m; c++) {
        if (isSafe(vertex, graph, color, c, V)) {
            color[vertex] = c; // Assign color

            // Recurse for the next vertex
            if (graphColoringUtil(graph, m, color, vertex + 1, V)) {
                return 1; // Return if successful
            }

            color[vertex] = 0; // Reset if not successful
        }
    }
    return 0; // Backtrack
}

// Main function to graph coloring
int graphColoring(int graph[MAX_VERTICES][MAX_VERTICES], int m, int V) {
    int color[MAX_VERTICES] = {0}; // Initialize colors

    // Call the utility function to color the graph
    return graphColoringUtil(graph, m, color, 0, V);
}