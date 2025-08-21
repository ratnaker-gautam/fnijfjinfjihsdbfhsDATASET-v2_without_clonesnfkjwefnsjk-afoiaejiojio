//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define NUM_GENERATIONS 10

int main()
{
    int grid[GRID_SIZE][GRID_SIZE] = {{0}};
    int i, j, k, l, generation = 0;
    int alive_cells = 0;

    // Initialize the grid
    for (i = 0; i < GRID_SIZE; i++)
    {
        for (j = 0; j < GRID_SIZE; j++)
        {
            grid[i][j] = rand() % 2;
        }
    }

    // Simulate generations
    for (generation = 0; generation < NUM_GENERATIONS; generation++)
    {
        // Calculate the number of alive cells
        for (i = 0; i < GRID_SIZE; i++)
        {
            for (j = 0; j < GRID_SIZE; j++)
            {
                alive_cells = 0;
                // Check the neighbors
                for (k = -1; k <= 1; k++)
                {
                    for (l = -1; l <= 1; l++)
                    {
                        if (grid[i + k][j + l] == 1)
                        {
                            alive_cells++;
                        }
                    }
                }
                // Update the cell
                if (grid[i][j] == 1 && alive_cells < 2)
                {
                    grid[i][j] = 0;
                }
                else if (grid[i][j] == 0 && alive_cells == 3)
                {
                    grid[i][j] = 1;
                }
            }
        }

        // Print the grid
        for (i = 0; i < GRID_SIZE; i++)
        {
            for (j = 0; j < GRID_SIZE; j++)
            {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }

        printf("\n");
    }

    return 0;
}