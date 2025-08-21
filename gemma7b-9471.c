//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 25

int main()
{
    int board[BOARD_SIZE] = {0};
    int i, j, k, l, generation = 0;
    srand(time(NULL));

    // Randomly initialize the board
    for (i = 0; i < BOARD_SIZE; i++)
    {
        board[i] = rand() % 2;
    }

    // Game loop
    while (1)
    {
        // Calculate the next generation
        for (k = 0; k < BOARD_SIZE; k++)
        {
            l = 0;
            for (i = -1; i <= 1; i++)
            {
                for (j = -1; j <= 1; j++)
                {
                    if (board[k] && board[k + i] && board[k + j])
                    {
                        l++;
                    }
                }
            }

            if (board[k] && l < 2)
            {
                board[k] = 0;
            }
            else if (!board[k] && l == 3)
            {
                board[k] = 1;
            }
        }

        // Print the board
        for (i = 0; i < BOARD_SIZE; i++)
        {
            printf("%d ", board[i]);
        }

        printf("\n");

        // Increment generation
        generation++;

        // Check if the game is over
        if (generation > 10)
        {
            break;
        }
    }

    return 0;
}