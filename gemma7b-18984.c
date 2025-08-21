//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE];
    int i, j;

    // Initialize the board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Set some initial cells to alive
    board[5][5] = 1;
    board[5][6] = 1;
    board[6][5] = 1;
    board[6][6] = 1;

    // Game of Life rules
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            int num_alive = 0;

            // Check the neighbors
            if (i > 0)
            {
                if (board[i - 1][j] == 1)
                {
                    num_alive++;
                }
            }
            if (i < MAX_SIZE - 1)
            {
                if (board[i + 1][j] == 1)
                {
                    num_alive++;
                }
            }
            if (j > 0)
            {
                if (board[i][j - 1] == 1)
                {
                    num_alive++;
                }
            }
            if (j < MAX_SIZE - 1)
            {
                if (board[i][j + 1] == 1)
                {
                    num_alive++;
                }
            }

            // Update the cell
            if (board[i][j] == 1 && num_alive < 2)
            {
                board[i][j] = 0;
            }
            else if (board[i][j] == 0 && num_alive == 3)
            {
                board[i][j] = 1;
            }
        }
    }

    // Print the final board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}