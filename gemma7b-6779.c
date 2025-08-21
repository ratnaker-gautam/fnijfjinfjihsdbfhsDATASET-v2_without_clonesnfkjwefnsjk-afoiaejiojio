//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int board[20][20] = {{0}};
    int i, j, k, l;

    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = 0;
        }
    }

    // Place Romeo and Juliet in the center
    board[10][10] = 1;
    board[10][11] = 1;
    board[11][10] = 1;
    board[11][11] = 1;

    // Simulate the game of life
    for (k = 0; k < 2; k++)
    {
        for (l = 0; l < 2; l++)
        {
            for (i = 0; i < 20; i++)
            {
                for (j = 0; j < 20; j++)
                {
                    int neighbors = 0;

                    // Count the number of neighbors
                    if (board[i-1][j] == 1) neighbors++;
                    if (board[i+1][j] == 1) neighbors++;
                    if (board[i][j-1] == 1) neighbors++;
                    if (board[i][j+1] == 1) neighbors++;

                    // Apply the Game of Life rules
                    if (board[i][j] == 1 && neighbors < 2) board[i][j] = 0;
                    if (board[i][j] == 0 && neighbors == 3) board[i][j] = 1;
                }
            }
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

    return 0;
}