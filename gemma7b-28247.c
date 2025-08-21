//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int **graph = (int **)malloc(MAX * MAX * sizeof(int));
    for (int i = 0; i < MAX; i++)
    {
        graph[i] = (int *)malloc(MAX * sizeof(int));
        for (int j = 0; j < MAX; j++)
        {
            graph[i][j] = 0;
        }
    }

    graph[0][1] = 1;
    graph[1][2] = 1;
    graph[2][3] = 1;
    graph[3][4] = 1;

    int colors[MAX] = {0, 0, 0, 0, 0};

    graph_coloring(graph, colors, MAX);

    for (int i = 0; i < MAX; i++)
    {
        printf("Vertex %d has color %d\n", i, colors[i]);
    }

    free(graph);
    free(colors);

    return 0;
}

void graph_coloring(int **graph, int *colors, int n)
{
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
            colors[i] = 1 + colors[0];
        }
        else
        {
            colors[i] = -1;
        }
    }
}