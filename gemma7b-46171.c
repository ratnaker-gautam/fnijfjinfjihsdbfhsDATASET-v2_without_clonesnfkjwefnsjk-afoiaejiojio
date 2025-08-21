//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define MAX_GENERATIONS 100

int main()
{
    int **grid = NULL;
    int generation = 0;
    int seed = time(NULL);

    // Allocate memory for the grid
    grid = (int**)malloc(GRID_SIZE * sizeof(int*));
    for (int i = 0; i < GRID_SIZE; i++)
    {
        grid[i] = (int*)malloc(GRID_SIZE * sizeof(int));
    }

    // Initialize the grid
    for (int i = 0; i < GRID_SIZE; i++)
    {
        for (int j = 0; j < GRID_SIZE; j++)
        {
            grid[i][j] = 0;
        }
    }

    // Set some random cells to alive
    srand(seed);
    for (int i = 0; i < GRID_SIZE; i++)
    {
        for (int j = 0; j < GRID_SIZE; j++)
        {
            if (rand() % 2 == 0)
            {
                grid[i][j] = 1;
            }
        }
    }

    // Game loop
    while (generation < MAX_GENERATIONS)
    {
        // Calculate the next generation
        calculateNextGeneration(grid);

        // Print the grid
        printGrid(grid);

        // Increment the generation
        generation++;
    }

    // Free memory
    for (int i = 0; i < GRID_SIZE; i++)
    {
        free(grid[i]);
    }
    free(grid);

    return 0;
}

void calculateNextGeneration(int **grid)
{
    int **nextGrid = NULL;
    int i, j, k, l;

    // Allocate memory for the next generation grid
    nextGrid = (int**)malloc(GRID_SIZE * sizeof(int*));
    for (i = 0; i < GRID_SIZE; i++)
    {
        nextGrid[i] = (int*)malloc(GRID_SIZE * sizeof(int));
    }

    // Calculate the next generation
    for (i = 0; i < GRID_SIZE; i++)
    {
        for (j = 0; j < GRID_SIZE; j++)
        {
            int numAliveNeighbors = 0;
            for (k = -1; k <= 1; k++)
            {
                for (l = -1; l <= 1; l++)
                {
                    if (grid[i + k][j + l] == 1)
                    {
                        numAliveNeighbors++;
                    }
                }
            }

            if (numAliveNeighbors < 2)
            {
                nextGrid[i][j] = 0;
            }
            else if (numAliveNeighbors == 2)
            {
                nextGrid[i][j] = grid[i][j];
            }
            else if (numAliveNeighbors == 3)
            {
                nextGrid[i][j] = 1;
            }
        }
    }

    // Copy the next generation grid to the current grid
    for (i = 0; i < GRID_SIZE; i++)
    {
        for (j = 0; j < GRID_SIZE; j++)
        {
            grid[i][j] = nextGrid[i][j];
        }
    }

    // Free memory
    for (i = 0; i < GRID_SIZE; i++)
    {
        free(nextGrid[i]);
    }
    free(nextGrid);
}

void printGrid(int **grid)
{
    for (int i = 0; i < GRID_SIZE; i++)
    {
        for (int j = 0; j < GRID_SIZE; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}