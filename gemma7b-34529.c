//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 10

int main()
{
    // Allocate memory for the grid
    int **grid = (int **)malloc(HEIGHT * sizeof(int *));
    for(int r = 0; r < HEIGHT; r++)
    {
        grid[r] = (int *)malloc(WIDTH * sizeof(int));
    }

    // Initialize the grid
    for(int r = 0; r < HEIGHT; r++)
    {
        for(int c = 0; c < WIDTH; c++)
        {
            grid[r][c] = 0;
        }
    }

    // Percolation simulation
    int iterations = 0;
    while(!Percolation(grid))
    {
        iterations++;
    }

    // Print the final grid
    for(int r = 0; r < HEIGHT; r++)
    {
        for(int c = 0; c < WIDTH; c++)
        {
            printf("%d ", grid[r][c]);
        }
        printf("\n");
    }

    // Free memory
    for(int r = 0; r < HEIGHT; r++)
    {
        free(grid[r]);
    }
    free(grid);

    return 0;
}

int Percolation(int **grid)
{
    // Check if the grid is saturated
    for(int r = 0; r < HEIGHT; r++)
    {
        for(int c = 0; c < WIDTH; c++)
        {
            if(grid[r][c] == 2)
            {
                return 0;
            }
        }
    }

    // Iterate over the grid and perform percolation
    for(int r = 0; r < HEIGHT; r++)
    {
        for(int c = 0; c < WIDTH; c++)
        {
            if(grid[r][c] == 1)
            {
                PercolationRecursive(grid, r, c);
            }
        }
    }

    // Return 1 if the grid is saturated
    return 1;
}

void PercolationRecursive(int **grid, int r, int c)
{
    // If the cell is not saturated and has not been visited
    if(grid[r][c] == 1 && grid[r][c] != 2)
    {
        // Mark the cell as visited
        grid[r][c] = 2;

        // Check the four neighboring cells
        PercolationRecursive(grid, r-1, c);
        PercolationRecursive(grid, r+1, c);
        PercolationRecursive(grid, r, c-1);
        PercolationRecursive(grid, r, c+1);
    }
}