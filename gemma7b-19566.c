//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int board[MAX][MAX];
    int i, j, x, y;

    // Initialize the board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            board[i][j] = 0;
        }
    }

    // Place the seeds
    board[5][5] = 1;
    board[4][6] = 1;
    board[3][7] = 1;

    // Percolation simulation
    for (x = 0; x < MAX; x++)
    {
        for (y = 0; y < MAX; y++)
        {
            if (board[x][y] == 1)
            {
                // Check the four neighbors
                if (board[x-1][y] == 0 && rand() % 2 == 0)
                    board[x-1][y] = 1;
                if (board[x+1][y] == 0 && rand() % 2 == 0)
                    board[x+1][y] = 1;
                if (board[x][y-1] == 0 && rand() % 2 == 0)
                    board[x][y-1] = 1;
                if (board[x][y+1] == 0 && rand() % 2 == 0)
                    board[x][y+1] = 1;
            }
        }
    }

    // Print the result
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}