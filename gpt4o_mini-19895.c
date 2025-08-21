//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define V 5 // Number of vertices
#define NO_COLOR -1 // No color assigned

// Function to check if the current color assignment is safe for vertex v
int is_safe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return 0; // Not safe, adjacent vertex has the same color
        }
    }
    return 1; // Safe to color
}

// Recursive function to solve the graph coloring problem using backtracking
int graph_coloring_util(int graph[V][V], int m, int color[], int v) {
    if (v == V) {
        return 1; // Successfully colored all vertices
    }

    for (int c = 1; c <= m; c++) {
        if (is_safe(graph, color, v, c)) {
            color[v] = c; // Assign color c to vertex v

            if (graph_coloring_util(graph, m, color, v + 1)) {
                return 1; // Proceed to color the next vertex
            }

            color[v] = NO_COLOR; // Reset the color (backtrack)
        }
    }
    return 0; // Couldn't color vertex v with any color
}

// Function to solve the graph coloring problem
void graph_coloring(int graph[V][V], int m) {
    int color[V];
    for (int i = 0; i < V; i++) {
        color[i] = NO_COLOR; // Initialize all vertices with no color
    }

    if (graph_coloring_util(graph, m, color, 0)) {
        printf("Graph can be colored with %d colors:\n", m);
        for (int i = 0; i < V; i++) {
            printf("Vertex %d: Color %d\n", i, color[i]);
        }
    } else {
        printf("Graph cannot be colored with %d colors.\n", m);
    }
}

// Function to create a sample graph
void create_sample_graph(int graph[V][V]) {
    // Example of a simple graph:
    // (0)---(1)
    //  | \   |
    // (2)---(3)
    //  |
    // (4)
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            graph[i][j] = 0; // Initialize all edges to 0
        }
    }
    
    // Adding edges
    graph[0][1] = graph[1][0] = 1;
    graph[0][2] = graph[2][0] = 1;
    graph[0][3] = graph[3][0] = 1;
    graph[1][3] = graph[3][1] = 1;
    graph[2][3] = graph[3][2] = 1;
    graph[2][4] = graph[4][2] = 1;
}

// Main function
int main() {
    int graph[V][V];
    int m = 3; // Number of colors

    create_sample_graph(graph); // Create the sample graph
    graph_coloring(graph, m); // Attempt to color the graph

    return 0;
}