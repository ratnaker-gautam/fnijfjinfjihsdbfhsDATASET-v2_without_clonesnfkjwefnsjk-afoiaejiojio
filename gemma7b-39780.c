//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int i, j, k, l, generation = 0;

    // Initialize the board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = 0;
        }
    }

    // Create a random pattern
    for (k = 0; k < 10; k++)
    {
        i = rand() % 20;
        j = rand() % 20;
        board[i][j] = 1;
    }

    // Game loop
    while (1)
    {
        generation++;
        // Calculate the next generation
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                int neighbors = 0;
                for (l = -1; l <= 1; l++)
                {
                    for (k = -1; k <= 1; k++)
                    {
                        if (board[i + l][j + k] == 1)
                        {
                            neighbors++;
                        }
                    }
                }
                if (board[i][j] == 1 && neighbors < 2)
                {
                    board[i][j] = 0;
                }
                else if (board[i][j] == 0 && neighbors == 3)
                {
                    board[i][j] = 1;
                }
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

        // Check if the game is over
        if (generation > 100)
        {
            break;
        }
    }

    return 0;
}