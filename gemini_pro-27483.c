//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define N 4

// Function to check if it is safe to assign color c to vertex v
int isSafe(int graph[N][N], int v, int color)
{
    for (int i = 0; i < N; i++)
    {
        if (graph[v][i] && color == graph[i][i])
            return 0;
    }
    return 1;
}

// A recursive utility function to solve the graph coloring problem
int graphColoringUtil(int graph[N][N], int m, int v, int color[])
{
    // If all vertices are assigned a color then return true
    if (v == N)
        return 1;

    // Consider this vertex v and try different colors
    for (int c = 1; c <= m; c++)
    {
        // Check if assignment of color c to v is safe
        if (isSafe(graph, v, c))
        {
            color[v] = c;

            // Recur to assign colors to rest of the vertices
            if (graphColoringUtil(graph, m, v + 1, color))
                return 1;

            // If assigning color c doesn't lead to a solution then remove it
            color[v] = 0;
        }
    }

    return 0;
}

// The function to solve the graph coloring problem
int graphColoring(int graph[N][N], int m)
{
    // Initialize all color values as 0
    int color[N] = {0};

    // Call graphColoringUtil() for vertex 0
    if (graphColoringUtil(graph, m, 0, color))
    {
        // Print the solution
        printf("Solution exists: ");
        for (int i = 0; i < N; i++)
            printf("%d ", color[i]);
        return 1;
    }

    printf("Solution does not exist");
    return 0;
}

// Driver program to test graph coloring
int main()
{
    /* Create following graph and find its chromatic number using
       the greedy algorithm
          (0)-----(1)
         |  \     |  /
         |   \    | /
         |    \   |/
          (2)-----(3)
    */
    int graph[N][N] = {{0, 1, 1, 1},
                        {1, 0, 1, 0},
                        {1, 1, 0, 1},
                        {1, 0, 1, 0}};
    int m = 3; // Number of colors

    graphColoring(graph, m);
    return 0;
}