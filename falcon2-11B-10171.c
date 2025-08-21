//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 30

int main()
{
    int grid[ROWS][COLS];
    int numPercolations;

    // Initialize the grid with random values
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            grid[i][j] = rand() % 2;
        }
    }

    // Print the initial grid
    printf("Initial Grid:\n");
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Perform percolation simulations
    for (numPercolations = 0; numPercolations < 100; numPercolations++)
    {
        // Flip all the grid cells with value 1
        for (int i = 0; i < ROWS; i++)
        {
            for (int j = 0; j < COLS; j++)
            {
                if (grid[i][j] == 1)
                {
                    for (int x = -1; x <= 1; x++)
                    {
                        for (int y = -1; y <= 1; y++)
                        {
                            if (i + x >= 0 && i + x < ROWS && j + y >= 0 && j + y < COLS)
                            {
                                grid[i + x][j + y] = 1;
                            }
                        }
                    }
                }
            }
        }

        // Check if percolation has occurred
        int numOpenPaths = 0;
        for (int i = 0; i < ROWS; i++)
        {
            for (int j = 0; j < COLS; j++)
            {
                if (grid[i][j] == 1)
                {
                    numOpenPaths++;
                }
            }
        }

        if (numOpenPaths == COLS * ROWS)
        {
            printf("Percolation occurred in simulation %d.\n", numPercolations + 1);
            break;
        }
    }

    return 0;
}