//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int graph[MAX][MAX] = {{0, 1, 1, 0, 0, 0, 0, 1, 0, 0},
                           {1, 0, 1, 1, 0, 0, 0, 0, 1, 0},
                           {1, 1, 0, 1, 0, 0, 0, 0, 0, 1},
                           {0, 1, 1, 0, 0, 1, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
                           {0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
                           {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
                           {1, 0, 0, 0, 0, 1, 0, 0, 1, 0},
                           {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
                           {0, 0, 1, 0, 0, 0, 0, 0, 0, 0}};

    int coloring[MAX] = {-1};

    graph_coloring(graph, coloring);

    for (int i = 0; i < MAX; i++)
    {
        printf("Vertex %d colored with color %d\n", i, coloring[i]);
    }

    return 0;
}

void graph_coloring(int **graph, int *coloring)
{
    int n = MAX;

    for (int i = 0; i < n; i++)
    {
        int available = 1;

        for (int j = 0; j < n; j++)
        {
            if (graph[i][j] && coloring[j] == coloring[i])
            {
                available = 0;
            }
        }

        if (available)
        {
            coloring[i] = 0;
        }
        else
        {
            coloring[i] = -1;
        }
    }

    return;
}