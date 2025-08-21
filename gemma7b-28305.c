//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create a 10x10 grid of cells
    int grid[10][10] = {{0}};

    // Randomly assign some cells to be alive
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if (rand() % 20 == 0)
            {
                grid[i][j] = 1;
            }
        }
    }

    // Simulate 10 generations
    for (int gen = 0; gen < 10; gen++)
    {
        // Calculate the number of neighbors for each cell
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                int neighbors = 0;
                if (grid[i-1][j] == 1) neighbors++;
                if (grid[i+1][j] == 1) neighbors++;
                if (grid[i][j-1] == 1) neighbors++;
                if (grid[i][j+1] == 1) neighbors++;
                if (grid[i-1][j-1] == 1) neighbors++;
                if (grid[i-1][j+1] == 1) neighbors++;
                if (grid[i+1][j-1] == 1) neighbors++;
                if (grid[i+1][j+1] == 1) neighbors++;

                // Apply the Game of Life rules
                if (grid[i][j] == 1 && neighbors < 2) grid[i][j] = 0;
                if (grid[i][j] == 0 && neighbors == 3) grid[i][j] = 1;
            }
        }
    }

    // Print the final grid
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}