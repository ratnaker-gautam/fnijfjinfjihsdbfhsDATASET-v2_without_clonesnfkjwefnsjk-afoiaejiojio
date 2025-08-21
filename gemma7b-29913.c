//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int seed = time(NULL);
    srand(seed);

    int board[20][20] = {{0}};

    // Randomly initialize the board
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Print the board
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Simulate the game of life
    for (int t = 0; t < 10; t++)
    {
        for (int i = 0; i < 20; i++)
        {
            for (int j = 0; j < 20; j++)
            {
                int neighbors = 0;
                // Count the number of neighbors
                for (int r = -1; r <= 1; r++)
                {
                    for (int c = -1; c <= 1; c++)
                    {
                        if (board[i + r][j + c] && board[i + r][j + c] != 0)
                        {
                            neighbors++;
                        }
                    }
                }

                // Apply the rules of life
                if (board[i][j] == 0 && neighbors == 3)
                {
                    board[i][j] = 1;
                }
                else if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3))
                {
                    board[i][j] = 0;
                }
            }
        }

        // Print the board
        for (int i = 0; i < 20; i++)
        {
            for (int j = 0; j < 20; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}