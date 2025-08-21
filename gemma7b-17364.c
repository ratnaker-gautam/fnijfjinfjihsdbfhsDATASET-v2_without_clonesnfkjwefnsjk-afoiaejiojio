//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int i, j, k, l, generation = 0;

    // Initialize the board with random live cells
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Game of Life iterations
    while (1)
    {
        generation++;
        for (k = 0; k < MAX_SIZE; k++)
        {
            for (l = 0; l < MAX_SIZE; l++)
            {
                int neighbors = 0;
                // Count the number of live neighbors
                for (i = -1; i <= 1; i++)
                {
                    for (j = -1; j <= 1; j++)
                    {
                        if (board[k + i][l + j] && k + i >= 0 && l + j >= 0)
                        {
                            neighbors++;
                        }
                    }
                }

                // Apply the Game of Life rules
                if (board[k][l] && neighbors < 2)
                {
                    board[k][l] = 0;
                }
                else if (board[k][l] && neighbors > 3)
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

        // Break out of the game
        if (generation >= 10)
        {
            break;
        }
    }

    return 0;
}