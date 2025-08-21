//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GENERATIONS 100

int main()
{
    int seed, generations, grid[20][20], i, j, k, l, x, y;
    time_t t;

    // Seed the random number generator
    srand(time(NULL));

    // Number of generations to simulate
    generations = MAX_GENERATIONS;

    // Create the grid
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            grid[i][j] = rand() % 2;
        }
    }

    // Simulate the game of life for the specified number of generations
    for (k = 0; k < generations; k++)
    {
        // Calculate the number of neighbors for each cell
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                x = i - 1;
                y = j - 1;
                l = 0;
                while (x <= i + 1 && y <= j + 1)
                {
                    if (grid[x][y] == 1)
                    {
                        l++;
                    }
                    x++;
                    y++;
                }

                // Apply the Game of Life rules
                if (grid[i][j] == 0 && l == 3)
                {
                    grid[i][j] = 1;
                }
                else if (grid[i][j] == 1 && (l < 2 || l > 3))
                {
                    grid[i][j] = 0;
                }
            }
        }
    }

    // Print the final grid
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}