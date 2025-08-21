//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define P_THRESHOLD 0.5

int grid[GRID_SIZE][GRID_SIZE];

int main()
{
    // Initialize random number generator
    srand(time(NULL));

    // Initialize grid to be closed
    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            grid[i][j] = 0;

    // Open sites with probability P_THRESHOLD
    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            if ((double)rand() / RAND_MAX < P_THRESHOLD)
                grid[i][j] = 1;

    // Print the grid
    for (int i = 0; i < GRID_SIZE; i++)
    {
        for (int j = 0; j < GRID_SIZE; j++)
            printf("%d ", grid[i][j]);
        printf("\n");
    }

    // Check for percolation
    int percolates = 0;
    for (int i = 0; i < GRID_SIZE; i++)
        if (grid[i][0] == 1)
        {
            // Check if there is a path to the bottom of the grid
            int pathFound = 0;
            for (int j = 0; j < GRID_SIZE; j++)
            {
                if (grid[GRID_SIZE - 1][j] == 1)
                {
                    pathFound = 1;
                    break;
                }
            }

            if (pathFound)
            {
                percolates = 1;
                break;
            }
        }

    if (percolates)
        printf("The grid percolates.\n");
    else
        printf("The grid does not percolate.\n");

    return 0;
}