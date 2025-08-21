//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 10
#define MAX_HEIGHT 10

int main()
{
    int board[MAX_WIDTH][MAX_HEIGHT];
    int i, j, x, y;

    // Initialize the board
    for (i = 0; i < MAX_WIDTH; i++)
    {
        for (j = 0; j < MAX_HEIGHT; j++)
        {
            board[i][j] = 0;
        }
    }

    // Create a random number of active cells
    int num_active_cells = rand() % 10 + 1;

    // Place the active cells randomly
    for (x = 0; x < num_active_cells; x++)
    {
        board[rand() % MAX_WIDTH][rand() % MAX_HEIGHT] = 1;
    }

    // Percolation simulation
    for (x = 0; x < MAX_WIDTH; x++)
    {
        for (y = 0; y < MAX_HEIGHT; y++)
        {
            if (board[x][y] == 1)
            {
                // Check the four neighbors
                if (board[x-1][y] == 1 || board[x+1][y] == 1 || board[x][y-1] == 1 || board[x][y+1] == 1)
                {
                    board[x][y] = 2;
                }
            }
        }
    }

    // Print the results
    for (i = 0; i < MAX_WIDTH; i++)
    {
        for (j = 0; j < MAX_HEIGHT; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}