//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: funny
#include <stdio.h>
#include <stdlib.h>

void play_game_of_life()
{
    int board[20][20] = {{0}};
    int i, j, k, l;

    // Create a random board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = rand() % 2;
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

    // Play the game
    for (k = 0; k < 10; k++)
    {
        for (l = 0; l < 20; l++)
        {
            for (i = 0; i < 20; i++)
            {
                for (j = 0; j < 20; j++)
                {
                    int num_alive = 0;
                    if (board[i - 1][j] == 1) num_alive++;
                    if (board[i + 1][j] == 1) num_alive++;
                    if (board[i][j - 1] == 1) num_alive++;
                    if (board[i][j + 1] == 1) num_alive++;

                    if (board[i][j] == 1 && num_alive < 2) board[i][j] = 0;
                    if (board[i][j] == 0 && num_alive == 3) board[i][j] = 1;
                }
            }
        }

        // Print the board after each iteration
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    }

    // Print the final board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    play_game_of_life();

    return 0;
}