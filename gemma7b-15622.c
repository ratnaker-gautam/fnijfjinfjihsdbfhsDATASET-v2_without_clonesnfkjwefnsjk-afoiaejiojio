//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int main()
{
    int board[MAX][MAX];
    int i, j, k, l, gen = 0, alive = 0, game_over = 0;

    // Initialize the board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            board[i][j] = 0;
        }
    }

    // Create a random pattern
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (rand() % 2 == 0)
            {
                board[i][j] = 1;
            }
        }
    }

    // Game loop
    while (!game_over)
    {
        gen++;
        alive = 0;

        // Check for alive cells
        for (i = 0; i < MAX; i++)
        {
            for (j = 0; j < MAX; j++)
            {
                alive = 0;
                k = -1;
                l = -1;

                // Count alive neighbors
                while (k++ < 3)
                {
                    while (l++ < 3)
                    {
                        if (board[i + k][j + l] == 1)
                        {
                            alive++;
                        }
                    }
                }

                // Apply rules
                if (board[i][j] == 1)
                {
                    if (alive < 2)
                    {
                        board[i][j] = 0;
                    }
                }
                else
                {
                    if (alive == 3)
                    {
                        board[i][j] = 1;
                    }
                }
            }
        }

        // Check if game is over
        for (i = 0; i < MAX; i++)
        {
            for (j = 0; j < MAX; j++)
            {
                if (board[i][j] == 1)
                {
                    game_over = 1;
                }
            }
        }

        // Print the board
        printf("Generation %d:\n", gen);
        for (i = 0; i < MAX; i++)
        {
            for (j = 0; j < MAX; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Pause
        system("pause");
    }

    return 0;
}