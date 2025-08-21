//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: satisfied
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

    int color[MAX] = {0};

    graph_coloring(graph, color);

    for(int i = 0; i < MAX; i++)
    {
        printf("Node %d has color %d\n", i, color[i]);
    }

    return 0;
}

void graph_coloring(int graph[MAX][MAX], int color[MAX])
{
    int i, j, k, max_color = 0;

    for(i = 0; i < MAX; i++)
    {
        for(j = 0; j < MAX; j++)
        {
            if(graph[i][j] && color[i] == color[j])
            {
                color[j] = max_color + 1;
            }
        }
    }

    max_color++;

    for(k = 0; k < MAX; k++)
    {
        color[k] = max_color;
    }
}