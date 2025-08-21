//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 20

int main()
{
    int board[MAX][MAX];
    int i, j, k, n, t, r, c;

    // Initialize the board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            board[i][j] = 0;
        }
    }

    // Seed the random number generator
    srand(time(NULL));

    // Generate the number of drops
    n = rand() % MAX + 1;

    // Simulate the drops
    for (t = 0; t < n; t++)
    {
        // Get the row and column of the drop
        r = rand() % MAX;
        c = rand() % MAX;

        // If the cell is empty, fill it
        if (board[r][c] == 0)
        {
            board[r][c] = 1;
        }
    }

    // Print the board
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