//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define V 5  // Number of vertices

// Function to check if the color assignment to a vertex is safe
int isSafe(int v, int graph[V][V], int color[], int c) {
    for (int i = 0; i < V; i++)
        if (graph[v][i] == 1 && color[i] == c)
            return 0; // Not safe if the adjacent vertex has the same color
    return 1; // Safe
}

// Recursive function to solve the m-coloring problem
int graphColorUtil(int graph[V][V], int m, int color[], int v) {
    if (v == V) 
        return 1; // If all vertices are assigned a color

    for (int c = 1; c <= m; c++) {
        if (isSafe(v, graph, color, c)) {
            color[v] = c; // Assign color c to vertex v
            if (graphColorUtil(graph, m, color, v + 1))
                return 1; // If successful, return true
            color[v] = 0; // Backtrack
        }
    }
    
    return 0; // If no color can be assigned, return false
}

// Function to solve the m-coloring problem using backtracking
void graphColoring(int graph[V][V], int m) {
    int *color = (int *)malloc(V * sizeof(int)); // Color array
    for (int i = 0; i < V; i++)
        color[i] = 0; // Initialize color assignments to 0

    if (graphColorUtil(graph, m, color, 0)) {
        printf("Solution exists: Assigned colors are: \n");
        for (int i = 0; i < V; i++)
            printf("Vertex %d -> Color %d\n", i + 1, color[i]);
    } else {
        printf("No solution exists\n");
    }
    
    free(color); // Free allocated memory
}

// Function to create a graph
void createGraph(int graph[V][V]) {
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            graph[i][j] = 0; // Initialize graph

    // Adding edges (example graph)
    graph[0][1] = graph[1][0] = 1; // Edge between vertex 1 and 2
    graph[0][2] = graph[2][0] = 1; // Edge between vertex 1 and 3
    graph[1][2] = graph[2][1] = 1; // Edge between vertex 2 and 3
    graph[1][3] = graph[3][1] = 1; // Edge between vertex 2 and 4
    graph[2][4] = graph[4][2] = 1; // Edge between vertex 3 and 5
}

int main() {
    int graph[V][V];
    createGraph(graph);
    int m = 3; // Number of colors

    graphColoring(graph, m); // Solve m-coloring problem

    return 0;
}