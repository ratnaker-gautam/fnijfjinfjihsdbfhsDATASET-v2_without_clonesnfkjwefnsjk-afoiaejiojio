//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: relaxed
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

// A recursive utility function to solve m coloring problem
int graphColoring(int graph[V][V], int m, int color[], int v)
{
    // If all vertices are assigned a color then return true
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
            if (graphColoring(graph, m, color, v + 1))
                return 1;

            // If assigning color c doesn't lead to a solution
            // then remove it
            color[v] = 0;
        }
    }

    // If no color can be assigned to this vertex then return false
    return 0;
}

// Driver code
int main()
{
    /* Create following graph and test whether it is 3 colorable
       (3)---(2)
       |   / |
       |  /  |
       | /   |
      (0)---(1)
    */
    int graph[V][V] = {
        {0, 1, 1, 1},
        {1, 0, 1, 0},
        {1, 1, 0, 1},
        {1, 0, 1, 0},
    };
    int m = 3; // Number of colors

    // Initialize all color values as 0. This initialization is
    // needed correct functioning of isSafe()
    int color[V];
    for (int i = 0; i < V; i++)
        color[i] = 0;

    if (graphColoring(graph, m, color, 0))
        printf("Graph can be colored with %d colors\n", m);
    else
        printf("Graph cannot be colored with %d colors\n", m);

    return 0;
}