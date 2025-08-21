//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int x, y, i, j, k, l, m, n, generation = 0;

    // Initialize the game board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = 0;
        }
    }

    // Create a random pattern
    for (i = 0; i < 10; i++)
    {
        x = rand() % 20;
        y = rand() % 20;
        board[x][y] = 1;
    }

    // Game loop
    while (1)
    {
        // Calculate the number of neighbors for each cell
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                k = 0;
                l = -1;
                m = -1;
                n = -1;

                // Iterate over the neighbors
                while (l++ < 2)
                {
                    while (m++ < 2)
                    {
                        if (board[i + l][j + m] && board[i + l][j + m] != -1)
                        {
                            k++;
                        }
                    }
                }

                // Apply the Game of Life rules
                if (board[i][j] == 1 && k < 2)
                {
                    board[i][j] = -1;
                }
                else if (board[i][j] == 0 && k == 3)
                {
                    board[i][j] = 1;
                }
            }
        }

        // Draw the game board
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Increment the generation
        generation++;

        // Check if the game is over
        if (generation == 100)
        {
            break;
        }
    }

    return 0;
}