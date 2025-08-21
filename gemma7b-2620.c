//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE];
    int i, j, k, l, generation = 0;

    // Initialize the board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Seed the board with life
    board[5][5] = 1;
    board[5][6] = 1;
    board[6][5] = 1;
    board[6][6] = 1;

    // Game loop
    while (1)
    {
        // Calculate the next generation
        for (k = 0; k < MAX_SIZE; k++)
        {
            for (l = 0; l < MAX_SIZE; l++)
            {
                int neighbors = 0;
                for (i = -1; i <= 1; i++)
                {
                    for (j = -1; j <= 1; j++)
                    {
                        if (board[k + i][l + j] == 1)
                        {
                            neighbors++;
                        }
                    }
                }

                if (board[k][l] == 1 && neighbors < 2)
                {
                    board[k][l] = 0;
                }
                else if (board[k][l] == 0 && neighbors == 3)
                {
                    board[k][l] = 1;
                }
            }
        }

        // Print the board
        for (i = 0; i < MAX_SIZE; i++)
        {
            for (j = 0; j < MAX_SIZE; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Increment the generation
        generation++;

        // Check if the game is over
        if (generation == 10)
        {
            break;
        }
    }

    return 0;
}