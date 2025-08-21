//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand(time(NULL));
    int i, j;
    int grid[100][100];

    for (i = 0; i < 100; i++)
    {
        for (j = 0; j < 100; j++)
        {
            grid[i][j] = 0;
        }
    }

    for (i = 0; i < 100; i++)
    {
        for (j = 0; j < 100; j++)
        {
            if (rand() % 2)
            {
                grid[i][j] = 1;
            }
            else
            {
                grid[i][j] = 0;
            }
        }
    }

    printf("Initial Grid: \n");
    for (i = 0; i < 100; i++)
    {
        for (j = 0; j < 100; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    int next_generation[100][100];

    for (i = 0; i < 100; i++)
    {
        for (j = 0; j < 100; j++)
        {
            next_generation[i][j] = 0;
        }
    }

    for (i = 0; i < 100; i++)
    {
        for (j = 0; j < 100; j++)
        {
            int neighbours = 0;

            if (i > 0 && grid[i - 1][j] == 1)
            {
                neighbours++;
            }
            if (i < 99 && grid[i + 1][j] == 1)
            {
                neighbours++;
            }
            if (j > 0 && grid[i][j - 1] == 1)
            {
                neighbours++;
            }
            if (j < 99 && grid[i][j + 1] == 1)
            {
                neighbours++;
            }

            if (grid[i][j] == 1)
            {
                if (neighbours < 2 || neighbours > 3)
                {
                    next_generation[i][j] = 0;
                }
                else
                {
                    next_generation[i][j] = 1;
                }
            }
            else
            {
                if (neighbours == 3)
                {
                    next_generation[i][j] = 1;
                }
                else
                {
                    next_generation[i][j] = 0;
                }
            }
        }
    }

    printf("\nNext Generation: \n");
    for (i = 0; i < 100; i++)
    {
        for (j = 0; j < 100; j++)
        {
            printf("%d ", next_generation[i][j]);
        }
        printf("\n");
    }

    return 0;
}