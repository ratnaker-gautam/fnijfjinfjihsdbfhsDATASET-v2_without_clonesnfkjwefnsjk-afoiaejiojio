//Code Llama-13B DATASET v1.0 Category: Graph Coloring Problem ; Style: authentic
// Graph Coloring Problem
#include <stdio.h>
#include <stdlib.h>

// Number of vertices and edges
#define V 4
#define E 5

// Adjacency matrix representation of the graph
int adj[V][V] = { { 0, 1, 1, 1 },
                 { 1, 0, 1, 0 },
                 { 1, 1, 0, 1 },
                 { 1, 0, 1, 0 } };

// Color array to store colors of vertices
int color[V];

// A utility function to check if the current color assignment is safe for vertex v
int isSafe(int v, int c)
{
    for (int i = 0; i < V; i++)
        if (adj[v][i] && color[i] == c)
            return 0;
    return 1;
}

// A recursive function to solve m colors problem
void graphColoring(int m)
{
    // base case
    if (m == 0)
        return;

    // Consider this vertex (i.e., this row)
    for (int i = 0; i < V; i++)
    {
        // Find a color that is not assigned to this vertex
        for (int c = 1; c <= m; c++)
        {
            // Check if assignment of c is fine
            if (isSafe(i, c))
            {
                // Assign the color c to this vertex
                color[i] = c;

                // Recur for rest of the vertices
                graphColoring(m - 1);

                // If solution found, return back (i.e., break)
                if (color[i])
                    return;

                // If no solution, then remove c from consideration
                color[i] = 0;
            }
        }
    }
}

// Driver code
int main()
{
    // Initialize all colors as 0
    for (int i = 0; i < V; i++)
        color[i] = 0;

    // Call graphColoring function to solve m colors problem
    graphColoring(3);

    // Print the solution
    printf("Solution Exists:"
           " Following are the assigned colors \n");
    for (int i = 0; i < V; i++)
        printf(" %d ", color[i]);

    return 0;
}