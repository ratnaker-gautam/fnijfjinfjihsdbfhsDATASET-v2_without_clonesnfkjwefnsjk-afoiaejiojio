//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

// Number of vertices in the graph
#define V 4

// Function to check if the given color assignment is valid for a given graph
bool isSafe(int graph[V][V], int color[], int v, int c)
{
    // Check if the given color is already assigned to an adjacent vertex
    for (int i = 0; i < V; i++)
    {
        if (graph[v][i] > 0 && color[i] == c)
        {
            return false;
        }
    }

    return true;
}

// Recursive function to solve the graph coloring problem
bool graphColoring(int graph[V][V], int color[], int m, int v)
{
    // If all vertices have been colored, return true
    if (v == V)
    {
        return true;
    }

    // Try all possible colors for the current vertex
    for (int c = 1; c <= m; c++)
    {
        // If the current color is safe to assign to the current vertex, assign it and recur for the next vertex
        if (isSafe(graph, color, v, c))
        {
            color[v] = c;
            if (graphColoring(graph, color, m, v + 1))
            {
                return true;
            }

            // If the current color does not lead to a valid solution, unassign it and try the next color
            color[v] = 0;
        }
    }

    // If no valid color can be assigned to the current vertex, return false
    return false;
}

// Function to print the solution
void printSolution(int color[])
{
    for (int i = 0; i < V; i++)
    {
        printf("Vertex %d is colored %d\n", i, color[i]);
    }
}

int main()
{
    int graph[V][V] = {
        {0, 1, 1, 1},
        {1, 0, 1, 0},
        {1, 1, 0, 1},
        {1, 0, 1, 0},
    };
    int m = 3; // Maximum number of colors allowed

    int color[V]; // Array to store the color assignment for each vertex
    for (int i = 0; i < V; i++)
    {
        color[i] = 0;
    }

    if (graphColoring(graph, color, m, 0))
    {
        printSolution(color);
    }
    else
    {
        printf("No valid solution exists for this graph and the given number of colors.\n");
    }

    return 0;
}