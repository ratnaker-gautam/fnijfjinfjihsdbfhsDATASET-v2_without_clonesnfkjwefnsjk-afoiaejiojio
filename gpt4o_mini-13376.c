//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: peaceful
#include <stdio.h>
#include <stdbool.h>

#define V 5  // Number of vertices in the graph

bool isSafe(int graph[V][V], int color[], int node, int c) {
    // Check for all adjacent vertices to see if
    // the color can be assigned safely.
    for (int i = 0; i < V; i++) {
        if (graph[node][i] && color[i] == c) {
            return false;
        }
    }
    return true;
}

bool graphColorUtil(int graph[V][V], int m, int color[], int node) {
    // If all vertices are processed, return true
    if (node == V) {
        return true;
    }

    // Try different colors for this vertex
    for (int c = 1; c <= m; c++) {
        // Check if assignment of color c to node is safe
        if (isSafe(graph, color, node, c)) {
            color[node] = c;  // Assign color c to node

            // Recur to assign colors to the rest of the vertices
            if (graphColorUtil(graph, m, color, node + 1)) {
                return true;
            }

            // If assignment doesn't lead to a solution, remove it (backtrack)
            color[node] = 0;
        }
    }
    return false;  // If no color can be assigned, return false
}

void graphColoring(int graph[V][V], int m) {
    int color[V] = {0};

    // Call the utility function to color the graph
    if (!graphColorUtil(graph, m, color, 0)) {
        printf("Solution does not exist\n");
        return;
    }

    // Print the solution
    printf("Solution exists: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++)
        printf("Vertex %d -> Color %d\n", i + 1, color[i]);
}

int main() {
    int graph[V][V] = {
        {0, 1, 1, 1, 0},
        {1, 0, 1, 0, 1},
        {1, 1, 0, 1, 1},
        {1, 0, 1, 0, 0},
        {0, 1, 1, 0, 0}
    };

    int m = 3;  // Number of colors
    graphColoring(graph, m);

    return 0;
}