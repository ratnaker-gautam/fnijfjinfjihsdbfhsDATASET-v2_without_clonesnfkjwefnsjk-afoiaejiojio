//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main()
{
    int board[MAX][MAX];
    int x, y, i, j, count = 0, seed;

    // Initialize the board
    for (x = 0; x < MAX; x++)
    {
        for (y = 0; y < MAX; y++)
        {
            board[x][y] = 0;
        }
    }

    // Randomly fill the board
    seed = time(NULL);
    srand(seed);
    for (x = 0; x < MAX; x++)
    {
        for (y = 0; y < MAX; y++)
        {
            board[x][y] = rand() % 2;
        }
    }

    // Percolation algorithm
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (board[i][j] == 1)
            {
                // Check the four neighbors
                if (board[i-1][j] == 1) board[i][j] = 1;
                if (board[i+1][j] == 1) board[i][j] = 1;
                if (board[i][j-1] == 1) board[i][j] = 1;
                if (board[i][j+1] == 1) board[i][j] = 1;
            }
        }
    }

    // Count the number of active sites
    for (x = 0; x < MAX; x++)
    {
        for (y = 0; y < MAX; y++)
        {
            if (board[x][y] == 1) count++;
        }
    }

    // Print the results
    printf("Number of active sites: %d\n", count);

    return 0;
}