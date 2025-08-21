//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Number of vertices in the graph
#define V 4

// Function to check if the given color is valid for the given vertex
bool isSafe(int graph[V][V], int color[], int v, int c)
{
    for (int i = 0; i < V; i++)
    {
        if (graph[v][i] && color[i] == c)
            return false;
    }
    return true;
}

// A recursive utility function to solve graph coloring problem
bool graphColoring(int graph[V][V], int color[], int m, int v)
{
    // If all vertices are assigned a color then return true
    if (v == V)
        return true;

    // Consider this vertex v and try different colors
    for (int c = 1; c <= m; c++)
    {
        // Check if assignment of color c to vertex v is safe
        if (isSafe(graph, color, v, c))
        {
            color[v] = c;

            // Recur for the next vertex
            if (graphColoring(graph, color, m, v + 1))
                return true;

            // If assigning color c doesn't lead to a solution then remove it
            color[v] = 0;
        }
    }

    // If no color can be assigned to this vertex then return false
    return false;
}

// Function to print the solution
void printSolution(int color[])
{
    printf("\nSolution exists: Following are the assigned colors:\n");
    for (int i = 0; i < V; i++)
        printf("%d ", color[i]);
    printf("\n");
}

// main function
int main()
{
    /* Create following graph and test whether it is
       3-colorable
     (3)---(2)
     |    / |
     |  /  |
     (0)---(1)
    */
    int graph[V][V] = {
        {0, 1, 1, 1},
        {1, 0, 1, 0},
        {1, 1, 0, 1},
        {1, 0, 1, 0},
    };
    int m = 3; // Number of colors

    // Initialize all color values as 0. This
    // initialization is needed correct functioning
    // of isSafe()
    int color[V];
    for (int i = 0; i < V; i++)
        color[i] = 0;

    if (graphColoring(graph, color, m, 0) == true)
        printSolution(color);
    else
        printf("Solution does not exist");
    return 0;
}