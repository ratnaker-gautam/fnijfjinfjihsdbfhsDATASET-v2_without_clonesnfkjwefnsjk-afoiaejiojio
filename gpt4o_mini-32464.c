//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define V 4  // Number of vertices in graph

// Function to check if the current color assignment is safe for vertex v
int isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return 0;  // Not safe to color vertex v with color c
        }
    }
    return 1;  // Safe to color
}

// Recursive function to solve m-coloring problem
int graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // Base case: If all vertices are assigned a color
    if (v == V) {
        return 1;
    }

    // Try different colors for vertex v
    for (int c = 1; c <= m; c++) {
        if (isSafe(graph, color, v, c)) {
            color[v] = c;  // Assign color c to vertex v

            // Recur to assign colors to the rest of the vertices
            if (graphColoringUtil(graph, m, color, v + 1)) {
                return 1;
            }

            // Backtrack
            color[v] = 0;  
        }
    }
    return 0;  // No feasible solution
}

// Function to initiate graph coloring
void graphColoring(int graph[V][V], int m) {
    int color[V];  // Store color assignment to vertices

    // Initialize all vertices as unassigned
    for (int i = 0; i < V; i++) {
        color[i] = 0;
    }

    // Call the recursive utility function
    if (graphColoringUtil(graph, m, color, 0)) {
        printf("Solution Exists: Following are the assigned colors:\n");
        for (int i = 0; i < V; i++) {
            printf("Vertex %d ---> Color %d\n", i + 1, color[i]);
        }
    } else {
        printf("Solution does not exist\n");
    }
}

// Function to create a graph with specific edges
void createGraph(int graph[V][V]) {
    // Initialize the graph with zeros
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }

    // Add edges to the graph (example: a simple connected graph)
    graph[0][1] = 1;
    graph[1][0] = 1;
    graph[1][2] = 1;
    graph[2][1] = 1;
    graph[2][3] = 1;
    graph[3][2] = 1;
    graph[0][3] = 1;
    graph[3][0] = 1;
}

// Main function to execute the program
int main() {
    int graph[V][V];
    int m = 3;  // Number of colors

    createGraph(graph);

    printf("Given graph:\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }

    graphColoring(graph, m);

    return 0;
}