//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int board[MAX][MAX];
    int x, y, i, j, seed, cascade = 0;

    // Seed the random number generator
    seed = rand() % MAX;

    // Create the Percolation Board
    for (x = 0; x < MAX; x++)
    {
        for (y = 0; y < MAX; y++)
        {
            board[x][y] = rand() % 2;
        }
    }

    // Simulate the Percolation Cascade
    while (cascade < MAX)
    {
        for (x = 0; x < MAX; x++)
        {
            for (y = 0; y < MAX; y++)
            {
                if (board[x][y] == 1 && board[x][y-1] == 1)
                {
                    board[x][y] = 2;
                    cascade++;
                }
            }
        }
    }

    // Print the Percolation Board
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