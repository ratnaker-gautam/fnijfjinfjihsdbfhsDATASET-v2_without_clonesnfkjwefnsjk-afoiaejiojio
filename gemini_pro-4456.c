//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

// The number of vertices
#define V 4

// The number of colors
#define C 3

// A utility function to check if the current color assignment is safe for vertex v
int isSafe(int v, int graph[V][V], int color[], int c)
{
    for (int i = 0; i < V; i++)
    {
        if (graph[v][i] && color[i] == c)
        {
            return 0;
        }
    }
    return 1;
}

// A recursive utility function to solve the m coloring problem
int graphColoring(int graph[V][V], int m, int color[], int v)
{
    // If all vertices are assigned a color then return true
    if (v == V)
    {
        return 1;
    }

    // Try all possible colors
    for (int c = 1; c <= m; c++)
    {
        // If it is safe to assign color then assign it
        if (isSafe(v, graph, color, c))
        {
            color[v] = c;

            // Recursively assign colors to the rest of the vertices
            if (graphColoring(graph, m, color, v + 1))
            {
                return 1;
            }

            // If assigning color c doesn't lead to a solution then remove it
            color[v] = 0;
        }
    }

    // If no color can be assigned to this vertex then return false
    return 0;
}

// Driver program to test graphColoring()
int main()
{
    /* Create following graph
     (0)--(1)--(2)
      |   / \   |
      |  /   \  |
      | /     \ |
     (3)-------(4)
    */
    int graph[V][V] = {
        {0, 1, 1, 1},
        {1, 0, 1, 0},
        {1, 1, 0, 1},
        {1, 0, 1, 0},
    };

    int m = 3; // Number of colors

    // Initialize all color values as 0
    int color[V];
    for (int i = 0; i < V; i++)
    {
        color[i] = 0;
    }

    // Check if the graph can be colored with m colors
    if (graphColoring(graph, m, color, 0))
    {
        printf("Graph can be colored with %d colors\n", m);
        for (int i = 0; i < V; i++)
        {
            printf("Vertex %d is colored with color %d\n", i, color[i]);
        }
    }
    else
    {
        printf("Graph cannot be colored with %d colors\n", m);
    }

    return 0;
}