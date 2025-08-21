//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int i, j, k, l;

    // Create a random board with some live cells
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Print the initial board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Simulate the Game of Life for 10 generations
    for (k = 0; k < 10; k++)
    {
        // Calculate the number of neighbors for each cell
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                l = 0;
                if (i > 0) l++;
                if (i < 19) l++;
                if (j > 0) l++;
                if (j < 19) l++;
                board[i][j] = l;
            }
        }

        // Update the cells according to the Game of Life rules
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                if (board[i][j] == 3) board[i][j] = 0;
                else if (board[i][j] == 2) board[i][j] = 1;
            }
        }
    }

    // Print the final board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}