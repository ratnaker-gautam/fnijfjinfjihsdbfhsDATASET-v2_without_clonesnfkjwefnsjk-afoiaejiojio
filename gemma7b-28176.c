//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: cheerful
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
                              {0, 0, 0, 0, 0, 0, 0, 0, 1, 0}};

    int colors[MAX] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    graph_coloring(graph, colors);

    printf("The graph coloring is complete.\n");

    for (int i = 0; i < MAX; i++)
    {
        printf("Node %d has color %d.\n", i, colors[i]);
    }

    return 0;
}

void graph_coloring(int graph[MAX][MAX], int colors[MAX])
{
    int i, j, k, available[MAX] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (graph[i][j] == 1 && colors[i] == 0)
            {
                available[j] = 1;
            }
        }
    }

    for (k = 0; k < MAX; k++)
    {
        colors[k] = available[k];
    }
}