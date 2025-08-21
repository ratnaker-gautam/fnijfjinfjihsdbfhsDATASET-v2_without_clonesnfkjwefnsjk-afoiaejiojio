//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAX_GENERATIONS 10

int main()
{
    int **grid;
    int rows, cols;
    int generation = 0;

    // Allocate memory for the grid
    rows = 10;
    cols = 10;
    grid = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++)
    {
        grid[i] = (int*)malloc(cols * sizeof(int));
    }

    // Initialize the grid
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            grid[i][j] = 0;
        }
    }

    // Game loop
    while (generation < MAX_GENERATIONS)
    {
        // Calculate the next generation
        calculateNextGeneration(grid, rows, cols);

        // Print the grid
        printGrid(grid, rows, cols);

        // Increment the generation
        generation++;
    }

    // Free the memory
    for (int i = 0; i < rows; i++)
    {
        free(grid[i]);
    }
    free(grid);

    return 0;
}

void calculateNextGeneration(int **grid, int rows, int cols)
{
    int **nextGrid = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++)
    {
        nextGrid[i] = (int*)malloc(cols * sizeof(int));
    }

    // Calculate the number of neighbors for each cell
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int neighbors = 0;
            // Check the cells to the left
            if (j - 1 >= 0)
            {
                neighbors++;
            }
            // Check the cells above
            if (i - 1 >= 0)
            {
                neighbors++;
            }
            // Check the cells to the right
            if (j + 1 < cols)
            {
                neighbors++;
            }
            // Check the cells below
            if (i + 1 < rows)
            {
                neighbors++;
            }

            // Apply the Game of Life rules
            if (grid[i][j] == 1 && neighbors < 2)
            {
                nextGrid[i][j] = 0;
            }
            else if (grid[i][j] == 1 && neighbors > 3)
            {
                nextGrid[i][j] = 0;
            }
            else
            {
                nextGrid[i][j] = grid[i][j];
            }
        }
    }

    // Copy the next generation grid to the current grid
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            grid[i][j] = nextGrid[i][j];
        }
    }

    // Free the memory
    for (int i = 0; i < rows; i++)
    {
        free(nextGrid[i]);
    }
    free(nextGrid);
}

void printGrid(int **grid, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}