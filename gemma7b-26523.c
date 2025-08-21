//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10

void drawGrid(int **grid)
{
    for(int r = 0; r < GRID_SIZE; r++)
    {
        for(int c = 0; c < GRID_SIZE; c++)
        {
            printf("%c ", grid[r][c] ? '*' : '.');
        }
        printf("\n");
    }
}

int main()
{
    int **grid = NULL;
    grid = (int **)malloc(GRID_SIZE * sizeof(int *));
    for(int r = 0; r < GRID_SIZE; r++)
    {
        grid[r] = (int *)malloc(GRID_SIZE * sizeof(int));
    }

    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid
    for(int r = 0; r < GRID_SIZE; r++)
    {
        for(int c = 0; c < GRID_SIZE; c++)
        {
            grid[r][c] = rand() % 2;
        }
    }

    // Play the game
    int generation = 0;
    while(1)
    {
        drawGrid(grid);
        printf("Generation: %d\n", generation++);

        // Calculate the next generation
        int **nextGrid = (int **)malloc(GRID_SIZE * sizeof(int *));
        for(int r = 0; r < GRID_SIZE; r++)
        {
            nextGrid[r] = (int *)malloc(GRID_SIZE * sizeof(int));
        }

        for(int r = 0; r < GRID_SIZE; r++)
        {
            for(int c = 0; c < GRID_SIZE; c++)
            {
                int numNeighbors = 0;
                for(int dr = -1; dr <= 1; dr++)
                {
                    for(int dc = -1; dc <= 1; dc++)
                    {
                        if(grid[r + dr][c + dc] && (dr == 0 || dc == 0))
                        {
                            numNeighbors++;
                        }
                    }
                }

                nextGrid[r][c] = (numNeighbors == 3) || (numNeighbors == 2 && grid[r][c] == 1);
            }
        }

        // Free the previous generation
        for(int r = 0; r < GRID_SIZE; r++)
        {
            free(grid[r]);
        }
        free(grid);

        // Copy the next generation to the current generation
        grid = nextGrid;

        // Check if the game is over
        if(grid[0][0] == 0)
        {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}