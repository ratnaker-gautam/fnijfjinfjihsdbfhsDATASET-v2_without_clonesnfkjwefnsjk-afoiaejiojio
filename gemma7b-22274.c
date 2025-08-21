//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: lively
#include <stdlib.h>
#include <stdio.h>

#define DIM 20

int main()
{
    int board[DIM][DIM];
    int x, y, i, j, percolates = 0;

    // Initialize the board
    for (i = 0; i < DIM; i++)
    {
        for (j = 0; j < DIM; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Simulate percolations
    for (i = 0; i < DIM; i++)
    {
        for (j = 0; j < DIM; j++)
        {
            if (board[i][j] == 1)
            {
                // Check if the cell is connected to a percolating cluster
                for (x = -1; x <= 1; x++)
                {
                    for (y = -1; y <= 1; y++)
                    {
                        if (board[i + x][j + y] == 1 && x != 0 && y != 0)
                        {
                            board[i][j] = -1;
                        }
                    }
                }
            }
        }
    }

    // Check if any cells are still percolating
    for (i = 0; i < DIM; i++)
    {
        for (j = 0; j < DIM; j++)
        {
            if (board[i][j] == 1)
            {
                percolates = 1;
            }
        }
    }

    // Print the results
    if (percolates)
    {
        printf("Percolation has occurred.\n");
    }
    else
    {
        printf("No percolation has occurred.\n");
    }

    return 0;
}