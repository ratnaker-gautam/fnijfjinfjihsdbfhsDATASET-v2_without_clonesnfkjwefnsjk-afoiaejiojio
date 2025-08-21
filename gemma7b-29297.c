//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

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
                              {0, 0, 0, 0, 0, 0, 0, 0, 1, 0}};

    int colors[MAX] = {0};

    graph_coloring(graph, colors);

    for (int i = 0; i < MAX; i++)
    {
        printf("Vertex %d has color %d\n", i, colors[i]);
    }

    return 0;
}

void graph_coloring(int graph[MAX][MAX], int colors[MAX])
{
    int n = 10; // Number of vertices

    for (int i = 0; i < n; i++)
    {
        int available = 1;
        for (int j = 0; j < n; j++)
        {
            if (graph[i][j] && colors[j] == colors[i])
            {
                available = 0;
            }
        }

        if (available)
        {
            colors[i] = 1;
        }
        else
        {
            colors[i] = -1; // Indicate that the vertex cannot be colored
        }
    }
}