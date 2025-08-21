//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int main()
{
    int graph[MAX][MAX] = {{0, 1, 1, 0, 0,
                              1, 0, 1, 0, 0,
                              1, 1, 0, 0, 0,
                              0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0}};

    int colors[MAX] = {0};

    int n = 5;
    int m = 5;

    graph_coloring(graph, colors, n, m);

    for (int i = 0; i < n; i++)
    {
        printf("Vertex %d has color %d\n", i, colors[i]);
    }

    return 0;
}

void graph_coloring(int graph[MAX][MAX], int colors[MAX], int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        int available = 1;
        for (int j = 0; j < m; j++)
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
            colors[i] = 0;
        }
    }
}