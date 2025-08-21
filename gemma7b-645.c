//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int graph[MAX][MAX] = {{0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
                              {1, 0, 1, 1, 0, 0, 0, 0, 0, 0},
                              {1, 1, 0, 1, 0, 0, 0, 0, 0, 0},
                              {0, 1, 1, 0, 1, 0, 0, 0, 0, 0},
                              {0, 0, 0, 1, 0, 1, 0, 0, 0, 0},
                              {0, 0, 0, 0, 1, 0, 1, 0, 0, 0},
                              {0, 0, 0, 0, 0, 1, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 1, 0, 1, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 1},
                              {0, 0, 0, 0, 0, 0, 0, 0, 1, 0}
    };

    int color[MAX] = {0};

    // Solve the graph coloring problem
    solveGraphColoring(graph, color);

    // Print the coloring
    for (int i = 0; i < MAX; i++)
    {
        printf("Vertex %d has color %d\n", i, color[i]);
    }

    return 0;
}

void solveGraphColoring(int graph[MAX][MAX], int color[MAX])
{
    // Create a list of available colors for each vertex
    int availableColors[MAX] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    // Iterate over the vertices
    for (int i = 0; i < MAX; i++)
    {
        // Iterate over the neighbors of the vertex
        for (int j = 0; j < MAX; j++)
        {
            // If the neighbor has the same color as the vertex, then the vertex is not available for that color
            if (graph[i][j] && color[j] == color[i])
            {
                availableColors[i] = 0;
            }
        }
    }

    // Find the first available color for each vertex
    for (int i = 0; i < MAX; i++)
    {
        if (availableColors[i])
        {
            color[i] = availableColors[i];
        }
    }
}