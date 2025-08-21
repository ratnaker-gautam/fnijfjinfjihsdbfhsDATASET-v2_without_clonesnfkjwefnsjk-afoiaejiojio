//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20

int main()
{
    // Create a random grid
    int grid[GRID_SIZE][GRID_SIZE] = {0};
    for (int r = 0; r < GRID_SIZE; r++)
    {
        for (int c = 0; c < GRID_SIZE; c++)
        {
            grid[r][c] = rand() % 2;
        }
    }

    // Simulate life for 10 generations
    for (int gen = 0; gen < 10; gen++)
    {
        // Calculate the next generation
        int next_grid[GRID_SIZE][GRID_SIZE] = {0};
        for (int r = 0; r < GRID_SIZE; r++)
        {
            for (int c = 0; c < GRID_SIZE; c++)
            {
                int neighbors = 0;
                for (int dr = -1; dr <= 1; dr++)
                {
                    for (int dc = -1; dc <= 1; dc++)
                    {
                        if (grid[r + dr][c + dc] == 1)
                        {
                            neighbors++;
                        }
                    }
                }
                next_grid[r][c] = (neighbors == 2) || (neighbors == 3);
            }
        }

        // Copy the next generation to the grid
        for (int r = 0; r < GRID_SIZE; r++)
        {
            for (int c = 0; c < GRID_SIZE; c++)
            {
                grid[r][c] = next_grid[r][c];
            }
        }
    }

    // Print the final grid
    for (int r = 0; r < GRID_SIZE; r++)
    {
        for (int c = 0; c < GRID_SIZE; c++)
        {
            printf("%d ", grid[r][c]);
        }
        printf("\n");
    }

    return 0;
}