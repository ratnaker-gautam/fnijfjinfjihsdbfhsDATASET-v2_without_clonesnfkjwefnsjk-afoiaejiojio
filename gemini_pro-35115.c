//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Number of vertices in the graph
#define V 4

// A utility function to check if the current color assignment
// is safe for vertex v
int isSafe(int graph[V][V], int color[], int v, int c)
{
    for (int i = 0; i < V; i++)
        if (graph[v][i] && c == color[i])
            return 0;
    return 1;
}

// A recursive utility function to solve graph coloring
// problem
int graphColoringUtil(int graph[V][V], int m, int color[], int v)
{
    // Base case: If all vertices are assigned a color then
    // return true
    if (v == V)
        return 1;

    // Consider this vertex v and try different colors
    for (int c = 1; c <= m; c++)
    {
        // Check if assignment of color c to vertex v is safe
        if (isSafe(graph, color, v, c))
        {
            color[v] = c;

            // Recur to assign colors to rest of the vertices
            if (graphColoringUtil(graph, m, color, v + 1))
                return 1;

            // If assigning color c doesn't lead to a solution
            // then remove it
            color[v] = 0;
        }
    }

    // If no color can be assigned to this vertex then return false
    return 0;
}

// The function to solve graph coloring problem
int graphColoring(int graph[V][V], int m)
{
    // Create an array to store colors assigned to all vertices
    int color[V];
    for (int i = 0; i < V; i++)
        color[i] = 0;

    // Call the recursive function to assign colors
    if (graphColoringUtil(graph, m, color, 0))
    {
        // Print the solution
        for (int i = 0; i < V; i++)
            printf("Vertex %d -> Color %d\n", i, color[i]);
        return 1;
    }

    return 0;
}

// Driver program to test graph coloring
int main()
{
    /* Create following graph
       (0)--(1)--(2)
       |   / \   |
       |  /   \  |
       | /     \ |
       (3)-------(4)    */
    int graph[V][V] = { { 0, 1, 1, 1 },
                        { 1, 0, 1, 0 },
                        { 1, 1, 0, 1 },
                        { 1, 0, 1, 0 } };

    int m = 3; // Number of different colors

    graphColoring(graph, m);

    return 0;
}