//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    int i, j, k, available_colors[MAX] = {0};

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (graph[i][j] && colors[j] == 0)
            {
                available_colors[i] = 1;
            }
        }
    }

    for (k = 0; k < MAX; k++)
    {
        int max_available_color = 0;

        for (i = 0; i < MAX; i++)
        {
            if (available_colors[i] > max_available_color)
            {
                max_available_color = available_colors[i];
            }
        }

        colors[k] = max_available_color;

        for (j = 0; j < MAX; j++)
        {
            if (graph[k][j] && colors[j] == colors[k])
            {
                available_colors[j] = 0;
            }
        }
    }
}