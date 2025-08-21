//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20

#define WATER_CELL 1

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {0};
    int x, y;

    // Seed the random number generator
    srand(time(NULL));

    // Create a random water distribution
    for (x = 0; x < BOARD_SIZE; x++)
    {
        for (y = 0; y < BOARD_SIZE; y++)
        {
            board[x][y] = rand() % WATER_CELL;
        }
    }

    // Percolation simulation
    for (x = 0; x < BOARD_SIZE; x++)
    {
        for (y = 0; y < BOARD_SIZE; y++)
        {
            if (board[x][y] == WATER_CELL)
            {
                // Check the four neighbors
                if (board[x-1][y] == WATER_CELL)
                {
                    board[x][y] = WATER_CELL;
                }
                if (board[x+1][y] == WATER_CELL)
                {
                    board[x][y] = WATER_CELL;
                }
                if (board[x][y-1] == WATER_CELL)
                {
                    board[x][y] = WATER_CELL;
                }
                if (board[x][y+1] == WATER_CELL)
                {
                    board[x][y] = WATER_CELL;
                }
            }
        }
    }

    // Print the resulting water distribution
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