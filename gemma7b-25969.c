//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

int main()
{
    int graph[MAX][MAX] = {{0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
                           {1, 0, 1, 1, 0, 0, 0, 0, 0, 0},
                           {1, 1, 0, 1, 1, 0, 0, 0, 0, 0},
                           {0, 1, 1, 0, 0, 1, 0, 0, 0, 0},
                           {0, 0, 1, 0, 0, 0, 1, 0, 0, 0},
                           {0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
                           {0, 0, 0, 0, 1, 0, 0, 0, 1, 0},
                           {0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
                           {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0, 1}};

    int colors[MAX] = {0};

    graph_coloring(graph, colors);

    printf("The graph coloring is complete.\n");

    for (int i = 0; i < MAX; i++)
    {
        printf("Vertex %d has been colored with color %d.\n", i, colors[i]);
    }

    return 0;
}

void graph_coloring(int graph[MAX][MAX], int colors[MAX])
{
    int i, j, k, available_colors[MAX];

    for (i = 0; i < MAX; i++)
    {
        available_colors[i] = MAX;
    }

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (graph[i][j] && colors[j] == 0)
            {
                available_colors[i] = available_colors[i] - 1;
            }
        }
    }

    for (i = 0; i < MAX; i++)
    {
        colors[i] = available_colors[i] + 1;
    }
}