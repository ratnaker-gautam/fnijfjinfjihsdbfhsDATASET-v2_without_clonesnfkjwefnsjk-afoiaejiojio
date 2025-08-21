//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {0};
    int x, y;

    // Seed the random number generator
    srand(time(NULL));

    // Fill the board randomly with occupied cells
    for (x = 0; x < BOARD_SIZE; x++)
    {
        for (y = 0; y < BOARD_SIZE; y++)
        {
            board[x][y] = rand() % 2;
        }
    }

    // Percolation algorithm
    for (x = 0; x < BOARD_SIZE; x++)
    {
        for (y = 0; y < BOARD_SIZE; y++)
        {
            if (board[x][y] == 1)
            {
                // Check if the cell is connected to any occupied cells to the left
                if (board[x - 1][y] == 1)
                {
                    board[x][y] = 2;
                }

                // Check if the cell is connected to any occupied cells above
                if (board[x][y - 1] == 1)
                {
                    board[x][y] = 2;
                }
            }
        }
    }

    // Print the board
    for (x = 0; x < BOARD_SIZE; x++)
    {
        for (y = 0; y < BOARD_SIZE; y++)
        {
            printf("%d ", board[x][y]);
        }
        printf("\n");
    }

    return 0;
}