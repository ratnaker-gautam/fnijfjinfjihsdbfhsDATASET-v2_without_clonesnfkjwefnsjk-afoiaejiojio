//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define V 5 // Total number of vertices

// Function prototypes
void colorGraph(int graph[V][V]);
int isSafe(int v, int color[], int graph[V][V], int c);
int graphColorUtil(int graph[V][V], int m, int color[], int v);

// Main entry point
int main() {
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 1, 0, 1},
        {1, 1, 0, 1, 0},
        {1, 0, 1, 0, 1},
        {0, 1, 0, 1, 0}
    };
    
    colorGraph(graph);
    return 0;
}

// Function to find a coloring solution
void colorGraph(int graph[V][V]) {
    int m = 3; // Set number of colors to 3
    int color[V];
    for (int i = 0; i < V; i++)
        color[i] = 0;

    if (graphColorUtil(graph, m, color, 0)) {
        printf("Coloring possible: \n");
        for (int i = 0; i < V; i++)
            printf("Vertex %d ---> Color %d\n", i, color[i]);
    } else {
        printf("Coloring not possible with %d colors.\n", m);
    }
}

// Util function for backtracking
int graphColorUtil(int graph[V][V], int m, int color[], int v) {
    if (v == V) // If all vertices are colored
        return 1;

    for (int c = 1; c <= m; c++) {
        if (isSafe(v, color, graph, c)) {
            color[v] = c; // Assign color c to vertex v
            if (graphColorUtil(graph, m, color, v + 1)) // Recur to assign colors to rest
                return 1;
            color[v] = 0; // Backtrack
        }
    }
    return 0; // No coloring possible
}

// Check if assignment of color c to vertex v is safe
int isSafe(int v, int color[], int graph[V][V], int c) {
    for (int i = 0; i < V; i++)
        if (graph[v][i] == 1 && color[i] == c)
            return 0; // Not safe, adjacent vertices have same color
    return 1; // Safe to color
}