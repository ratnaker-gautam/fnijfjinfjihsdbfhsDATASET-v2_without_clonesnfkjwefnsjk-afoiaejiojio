//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int i, j, k, l;

    // Initialize the board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Create a random pattern
    board[5][5] = 1;
    board[5][6] = 1;
    board[6][5] = 1;
    board[6][6] = 1;

    // Game of Life rules
    for (k = 0; k < MAX_SIZE; k++)
    {
        for (l = 0; l < MAX_SIZE; l++)
        {
            int neighbors = 0;

            // Count the number of neighbors
            if (board[k-1][l] == 1) neighbors++;
            if (board[k+1][l] == 1) neighbors++;
            if (board[k][l-1] == 1) neighbors++;
            if (board[k][l+1] == 1) neighbors++;

            // Apply the rules
            if (board[k][l] == 1 && neighbors < 2) board[k][l] = 0;
            if (board[k][l] == 0 && neighbors == 3) board[k][l] = 1;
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