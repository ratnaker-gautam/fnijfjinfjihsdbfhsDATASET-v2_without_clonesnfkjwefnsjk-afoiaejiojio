//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int board[10][10];
    int i, j, k, l, r, c, n, generation = 0;

    // Initialize the board
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            board[i][j] = 0;
        }
    }

    // Seed the random number generator
    srand(time(NULL));

    // Create the initial pattern
    board[5][5] = 1;
    board[5][6] = 1;
    board[6][5] = 1;
    board[6][6] = 1;
    board[6][7] = 1;

    // Simulate the game of life for 10 generations
    for (generation = 0; generation < 10; generation++)
    {
        // Calculate the number of neighbors for each cell
        for (i = 0; i < 10; i++)
        {
            for (j = 0; j < 10; j++)
            {
                n = 0;
                r = i - 1;
                c = j - 1;

                // Iterate over the neighbors
                for (k = 0; k < 3; k++)
                {
                    for (l = 0; l < 3; l++)
                    {
                        if (r >= 0 && c >= 0 && board[r][c] == 1)
                        {
                            n++;
                        }
                    }
                }

                // Apply the rules of life
                if (board[i][j] == 0 && n == 3)
                {
                    board[i][j] = 1;
                }
                else if (board[i][j] == 1 && (n < 2 || n > 3))
                {
                    board[i][j] = 0;
                }
            }
        }
    }

    // Print the final board
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}