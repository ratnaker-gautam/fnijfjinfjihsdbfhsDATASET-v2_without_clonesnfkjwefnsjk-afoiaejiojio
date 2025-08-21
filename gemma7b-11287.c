//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define DIM 50

int main()
{
    int **grid = NULL;
    int i, j, k, seed, percolates = 0;

    seed = time(NULL);
    srand(seed);

    grid = (int**)malloc(DIM * sizeof(int*));
    for (i = 0; i < DIM; i++)
    {
        grid[i] = (int*)malloc(DIM * sizeof(int));
        for (j = 0; j < DIM; j++)
        {
            grid[i][j] = rand() % 2;
        }
    }

    for (i = 0; i < DIM; i++)
    {
        for (j = 0; j < DIM; j++)
        {
            if (grid[i][j] == 1)
            {
                percolates++;
                // Mark all connected cells as wet
                mark_wet(grid, i, j);
            }
        }
    }

    printf("Number of percolating clusters: %d\n", percolates);

    for (i = 0; i < DIM; i++)
    {
        free(grid[i]);
    }
    free(grid);

    return 0;
}

void mark_wet(int **grid, int i, int j)
{
    int r, c;

    if (grid[i][j] != 1)
    {
        return;
    }

    grid[i][j] = 2;

    for (r = -1; r <= 1; r++)
    {
        for (c = -1; c <= 1; c++)
        {
            if (grid[i + r][j + c] == 1 && grid[i + r][j + c] != 2)
            {
                mark_wet(grid, i + r, j + c);
            }
        }
    }
}