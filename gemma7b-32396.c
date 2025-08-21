//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int board[20][20] = {{0}};
    int i, j, k, l, generation = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Create a random board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Simulate life for 10 generations
    for (generation = 0; generation < 10; generation++)
    {
        // Calculate the number of neighbors for each cell
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                k = 0;
                l = -1;
                while (l++ < 3)
                {
                    if (board[i - 1][j] == 1)
                        k++;
                    if (board[i + 1][j] == 1)
                        k++;
                    if (board[i][j - 1] == 1)
                        k++;
                    if (board[i][j + 1] == 1)
                        k++;
                }

                // Apply the Game of Life rules
                if (board[i][j] == 1 && k < 2)
                    board[i][j] = 0;
                else if (board[i][j] == 0 && k == 3)
                    board[i][j] = 1;
            }
        }

        // Print the board
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Pause the game
        system("pause");
    }

    return 0;
}