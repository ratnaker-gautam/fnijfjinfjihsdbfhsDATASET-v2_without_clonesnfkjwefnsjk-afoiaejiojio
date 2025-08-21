//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 8  // Number of vertices in the graph

// A utility function to check if the current color assignment is safe for vertex v
bool isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return false;
        }
    }
    return true;
}

// A utility function to solve the m-coloring problem using backtracking
bool graphColoringUtil(int graph[V][V], int m, int color[], int v) {
    // Base case: If all vertices are assigned a color then return true
    if (v == V) {
        return true;
    }

    // Consider this vertex v and try different colors
    for (int c = 1; c <= m; c++) {
        if (isSafe(graph, color, v, c)) {
            color[v] = c;  // Assign color c to vertex v

            // Recur to assign colors to the rest of the vertices
            if (graphColoringUtil(graph, m, color, v + 1)) {
                return true;
            }

            // If assigning color c doesn't lead to a solution then remove it
            color[v] = 0;
        }
    }
    return false; // If no color can be assigned to this vertex then return false
}

// The function to solve m-coloring problem. It uses graphColoringUtil
void graphColoring(int graph[V][V], int m) {
    int color[V]; // color[i] stores the color assigned to vertex i
    for (int i = 0; i < V; i++) {
        color[i] = 0; // Initialize all vertices as unassigned
    }

    // Call graphColoringUtil and check if it can color the graph
    if (graphColoringUtil(graph, m, color, 0)) {
        printf("SolutionExists: Following are the assigned colors:\n");
        for (int i = 0; i < V; i++) {
            printf("Vertex %d -> Color %d\n", i, color[i]);
        }
    } else {
        printf("SolutionDoesNotExist: No solution exists for the given number of colors.\n");
    }
}

// Function to create a random graph
void createRandomGraph(int graph[V][V], int edges) {
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            graph[i][j] = 0; // Initialize all edges to 0 (no edges)
        }
    }

    // Randomly create edges
    for (int i = 0; i < edges; i++) {
        int src = rand() % V;
        int dest = rand() % V;
        while (src == dest || graph[src][dest] == 1) {
            dest = rand() % V; // Ensure no self-loop and no duplicate edge
        }
        graph[src][dest] = 1;
        graph[dest][src] = 1; // For undirected graph
    }
}

int main() {
    // Create a random graph with a specified number of edges
    int graph[V][V];
    int edges = 10; // Number of edges in the random graph
    createRandomGraph(graph, edges);

    // Number of colors to be used
    int m = 3;

    // Print the adjacency matrix of the graph
    printf("Adjacency Matrix of the graph:\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }

    // Attempt to color the graph
    graphColoring(graph, m);
    return 0;
}