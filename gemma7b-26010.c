//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE];
    int x, y, i, j, num_drops, drops_placed, seed;

    // Initialize the board
    for (i = 0; i < BOARD_SIZE; i++)
    {
        for (j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Seed the random number generator
    srand(time(NULL));

    // Number of drops to place
    num_drops = rand() % 11 + 10;

    // Place the drops
    for (i = 0; i < num_drops; i++)
    {
        x = rand() % BOARD_SIZE;
        y = rand() % BOARD_SIZE;
        board[x][y] = 1;
    }

    // Percolation algorithm
    for (i = 0; i < BOARD_SIZE; i++)
    {
        for (j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == 1)
            {
                // Check the four neighbors
                if (board[i-1][j] == 1)
                {
                    board[i][j] = 2;
                }
                if (board[i+1][j] == 1)
                {
                    board[i][j] = 2;
                }
                if (board[i][j-1] == 1)
                {
                    board[i][j] = 2;
                }
                if (board[i][j+1] == 1)
                {
                    board[i][j] = 2;
                }
            }
        }
    }

    // Print the results
    for (i = 0; i < BOARD_SIZE; i++)
    {
        for (j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}