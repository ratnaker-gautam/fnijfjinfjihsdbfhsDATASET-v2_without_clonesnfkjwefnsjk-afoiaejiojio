//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Number of vertices in the graph
#define V 4

// adjacency matrix
int adj[V][V] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
};

// A utility function that returns true if
// there is a conflict between the colored
// vertices
int isSafe(int v, int color[], int c)
{
    for (int i = 0; i < V; i++)
        if (adj[v][i] && color[i] == c)
            return 0;
    return 1;
}

// A recursive utility function to solve m
// coloring problem
int graphColoring(int v, int m, int color[])
{
    // If all vertices are assigned a color then
    // return true
    if (v == V)
        return 1;

    // Consider all possible colors
    for (int c = 1; c <= m; c++)
    {
        // Check if assignment of color c to v
        // is safe
        if (isSafe(v, color, c))
        {
            color[v] = c;
            // Recur for the next vertex
            if (graphColoring(v + 1, m, color))
                return 1;
            // If assigning color c doesn't lead to a
            // solution then remove it
            color[v] = 0;
        }
    }

    // If no color can be assigned to this vertex
    // then return false
    return 0;
}

// driver program to test above function
int main()
{
    // Create an array to store colors of vertices
    int color[V];
    for (int i = 0; i < V; i++)
        color[i] = 0;

    // Number of colors
    int m = 3;

    if (graphColoring(0, m, color) == 0)
    {
        printf("Solution does not exist");
        return 0;
    }

    // Print the solution
    printf("Solution exists:"
           " Following are the assigned colors \n");
    for (int i = 0; i < V; i++)
        printf(" %d ", color[i]);
    printf("\n");
    return 0;
}