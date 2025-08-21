//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DIM 10
#define MAX_ITERATIONS 1000

int main()
{
    int i, j, k, iteration = 0, grid[DIM][DIM] = {0};

    // Initialize the grid
    for (i = 0; i < DIM; i++)
    {
        for (j = 0; j < DIM; j++)
        {
            grid[i][j] = rand() % 2;
        }
    }

    // Simulate percolation
    while (iteration < MAX_ITERATIONS)
    {
        for (i = 0; i < DIM; i++)
        {
            for (j = 0; j < DIM; j++)
            {
                if (grid[i][j] == 1)
                {
                    // Check if the neighbor cells are wet
                    if (grid[i-1][j] == 1 && grid[i+1][j] == 1 && grid[i][j-1] == 1 && grid[i][j+1] == 1)
                    {
                        // If all neighbors are wet, the cell becomes wet
                        grid[i][j] = 2;
                    }
                }
            }
        }
        iteration++;
    }

    // Print the final grid
    for (i = 0; i < DIM; i++)
    {
        for (j = 0; j < DIM; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}