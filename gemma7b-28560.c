//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int x, y, i, j, gen = 0, game_over = 0;

    // Initialize the board
    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            board[x][y] = 0;
        }
    }

    // Place some random cells
    for (i = 0; i < 100; i++)
    {
        x = rand() % 20;
        y = rand() % 20;
        board[x][y] = 1;
    }

    // Game loop
    while (!game_over)
    {
        gen++;
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                int neighbors = 0;
                // Count the number of neighbors
                for (i = -1; i <= 1; i++)
                {
                    for (j = -1; j <= 1; j++)
                    {
                        if (board[x + i][y + j] == 1)
                        {
                            neighbors++;
                        }
                    }
                }

                // Apply the rules of life
                if (board[x][y] == 1)
                {
                    if (neighbors < 2 || neighbors > 3)
                    {
                        board[x][y] = 0;
                    }
                }
                else
                {
                    if (neighbors == 3)
                    {
                        board[x][y] = 1;
                    }
                }
            }
        }

        // Check if the game is over
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                if (board[x][y] == 0)
                {
                    game_over = 1;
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

        // Pause the game
        system("pause");
    }

    return 0;
}