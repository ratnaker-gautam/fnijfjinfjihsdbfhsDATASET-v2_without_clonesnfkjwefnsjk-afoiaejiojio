//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

int main()
{
    // Allocate memory for the grid
    int **grid = (int **)malloc(MAX_SIZE * sizeof(int *));
    for (int i = 0; i < MAX_SIZE; i++)
    {
        grid[i] = (int *)malloc(MAX_SIZE * sizeof(int));
    }

    // Initialize the grid
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            grid[i][j] = 0;
        }
    }

    // Place the obstacles
    grid[2][2] = 1;
    grid[3][2] = 1;
    grid[4][2] = 1;
    grid[2][3] = 1;

    // Run the simulation
    percolation(grid);

    // Print the grid
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Free the memory
    for (int i = 0; i < MAX_SIZE; i++)
    {
        free(grid[i]);
    }
    free(grid);

    return 0;
}

void percolation(int **grid)
{
    // Iterate over the grid
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            // If the cell is not an obstacle and it has not been visited yet
            if (grid[i][j] == 0)
            {
                // Mark the cell as visited
                grid[i][j] = 1;

                // Check if the cell is connected to the top or left cell
                if (grid[i - 1][j] == 1 || grid[i][j - 1] == 1)
                {
                    // Connect the cell to the top or left cell
                    grid[i][j] = 2;
                }
            }
        }
    }
}