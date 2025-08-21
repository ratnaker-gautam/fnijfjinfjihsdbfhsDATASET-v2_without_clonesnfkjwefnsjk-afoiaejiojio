//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10

int main()
{
    int board[N][N], i, j, x, y;
    int seed, percolate, drop, count = 0;
    srand(time(NULL));

    // Initialize the board
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
        {
            board[i][j] = 0;
        }
    }

    // Seed the Percolation
    seed = rand() % 100;
    percolate = seed / 2;

    // Drop the Water
    drop = rand() % N;
    board[drop][drop] = 1;

    // Percolation Algorithm
    while (count < percolate)
    {
        for (i = 0; i < N; i++)
        {
            for (j = 0; j < N; j++)
            {
                if (board[i][j] == 1)
                {
                    x = rand() % N;
                    y = rand() % N;
                    if (board[x][y] == 0)
                    {
                        board[x][y] = 1;
                        count++;
                    }
                }
            }
        }
    }

    // Print the Board
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}