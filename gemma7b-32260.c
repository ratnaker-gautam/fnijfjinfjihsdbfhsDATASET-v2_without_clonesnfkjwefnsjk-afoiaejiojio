//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GENERATIONS 100
#define GRID_SIZE 10

int main()
{
    int **grid = NULL;
    int generation = 0;

    // Initialize the game grid
    grid = initializeGrid();

    // Seed the random number generator
    srand(time(NULL));

    // Simulate the game for a number of generations
    for (generation = 0; generation < MAX_GENERATIONS; generation++)
    {
        // Calculate the next generation of cells
        calculateNextGeneration(grid);

        // Print the game grid
        printGrid(grid);
    }

    // Free the game grid
    freeGrid(grid);

    return 0;
}

void initializeGrid(int **grid)
{
    int i, j;

    // Allocate memory for the grid
    grid = (int **)malloc(GRID_SIZE * sizeof(int *));
    for (i = 0; i < GRID_SIZE; i++)
    {
        grid[i] = (int *)malloc(GRID_SIZE * sizeof(int));
        for (j = 0; j < GRID_SIZE; j++)
        {
            grid[i][j] = 0;
        }
    }

    return grid;
}

void calculateNextGeneration(int **grid)
{
    int i, j, neighborCount;

    // Calculate the number of neighbors for each cell
    for (i = 0; i < GRID_SIZE; i++)
    {
        for (j = 0; j < GRID_SIZE; j++)
        {
            neighborCount = countNeighbors(grid, i, j);

            // Apply the Game of Life rules
            if (neighborCount < 2)
            {
                grid[i][j] = 0;
            }
            else if (neighborCount == 2)
            {
                grid[i][j] = grid[i][j];
            }
            else if (neighborCount > 3)
            {
                grid[i][j] = 0;
            }
        }
    }

    return;
}

void printGrid(int **grid)
{
    int i, j;

    // Print the game grid
    for (i = 0; i < GRID_SIZE; i++)
    {
        for (j = 0; j < GRID_SIZE; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return;
}

void freeGrid(int **grid)
{
    int i;

    // Free the game grid
    for (i = 0; i < GRID_SIZE; i++)
    {
        free(grid[i]);
    }
    free(grid);

    return;
}

int countNeighbors(int **grid, int i, int j)
{
    int neighborCount = 0;

    // Count the number of neighbors to the cell at (i, j)
    if (i > 0)
    {
        neighborCount++;
    }
    if (i < GRID_SIZE - 1)
    {
        neighborCount++;
    }
    if (j > 0)
    {
        neighborCount++;
    }
    if (j < GRID_SIZE - 1)
    {
        neighborCount++;
    }

    return neighborCount;
}