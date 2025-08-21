//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: secure
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int graph[MAX][MAX] = {{0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
                              {1, 0, 1, 1, 0, 0, 0, 0, 0, 0},
                              {1, 1, 0, 1, 1, 0, 0, 0, 0, 0},
                              {0, 1, 1, 0, 0, 1, 0, 0, 0, 0},
                              {0, 0, 1, 0, 0, 0, 1, 0, 0, 0},
                              {0, 0, 0, 1, 0, 0, 1, 0, 0, 0},
                              {0, 0, 0, 0, 1, 1, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 1, 0, 1, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 1},
                              {0, 0, 0, 0, 0, 0, 0, 0, 1, 0}
                             };

    int coloring[MAX] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    graph_coloring(graph, coloring);

    return 0;
}

void graph_coloring(int graph[MAX][MAX], int coloring[MAX])
{
    int i, j, k, max_color = 0;

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (graph[i][j] && coloring[i] != coloring[j])
            {
                max_color = 1;
            }
        }
    }

    if (max_color)
    {
        printf("No proper coloring.\n");
    }
    else
    {
        printf("Proper coloring.\n");
    }
}