//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int board[20][20] = {{0}};
    int generation = 0;
    int x, y, z, r;

    // Seed random number generator
    srand(time(NULL));

    // Initialize the board
    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            board[x][y] = rand() % 3;
        }
    }

    // Game loop
    while (generation < 10)
    {
        // Calculate the next generation
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                r = 0;
                for (z = -1; z <= 1; z++)
                {
                    if (board[x + z][y] == 1)
                    {
                        r++;
                    }
                }
                if (board[x][y] == 1 && r < 2)
                {
                    board[x][y] = 0;
                }
                else if (board[x][y] == 0 && r == 3)
                {
                    board[x][y] = 1;
                }
            }
        }

        // Print the board
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                printf("%d ", board[x][y]);
            }
            printf("\n");
        }

        // Increment the generation
        generation++;
    }

    return 0;
}