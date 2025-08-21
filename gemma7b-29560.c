//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int main()
{
    int board[MAX][MAX];
    int x, y, i, j, next_board[MAX][MAX];

    // Initialize the board
    for (x = 0; x < MAX; x++)
    {
        for (y = 0; y < MAX; y++)
        {
            board[x][y] = 0;
        }
    }

    // Create a random pattern
    board[5][5] = 1;
    board[5][6] = 1;
    board[6][5] = 1;
    board[6][6] = 1;
    board[7][5] = 1;

    // Simulate life
    for (i = 0; i < 20; i++)
    {
        // Calculate the next generation
        for (x = 0; x < MAX; x++)
        {
            for (y = 0; y < MAX; y++)
            {
                next_board[x][y] = 0;
                for (j = -1; j <= 1; j++)
                {
                    for (int k = -1; k <= 1; k++)
                    {
                        if (board[x + j][y + k] == 1)
                        {
                            next_board[x][y]++;
                        }
                    }
                }
            }
        }

        // Update the board
        for (x = 0; x < MAX; x++)
        {
            for (y = 0; y < MAX; y++)
            {
                if (next_board[x][y] < 2)
                {
                    board[x][y] = 0;
                }
                else if (next_board[x][y] == 2)
                {
                    board[x][y] = 1;
                }
            }
        }
    }

    // Print the final board
    for (x = 0; x < MAX; x++)
    {
        for (y = 0; y < MAX; y++)
        {
            printf("%d ", board[x][y]);
        }
        printf("\n");
    }

    return 0;
}