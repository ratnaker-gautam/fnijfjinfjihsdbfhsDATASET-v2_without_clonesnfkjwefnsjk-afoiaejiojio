//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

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
                           {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 1, 0, 0}};

    int color[MAX] = {0};
    int i, j, k, count = 0;

    system("clear");

    // Graph coloring algorithm
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (graph[i][j] && color[i] != color[j])
            {
                color[j] = color[i] + 1;
            }
        }
    }

    // Printing the colored graph
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%d ", color[graph[i][j]] + 1);
        }
        printf("\n");
    }

    printf("The number of colors used is: %d\n", count);

    return 0;
}