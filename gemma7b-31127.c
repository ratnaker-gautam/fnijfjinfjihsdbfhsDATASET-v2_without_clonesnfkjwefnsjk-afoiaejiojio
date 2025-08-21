//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int i, j, k, l, r, c;

    // Initialize the board with random cells
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Print the initial board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Simulate life for 10 generations
    for (k = 0; k < 10; k++)
    {
        // Calculate the number of neighbors for each cell
        for (i = 0; i < MAX_SIZE; i++)
        {
            for (j = 0; j < MAX_SIZE; j++)
            {
                r = i - 1;
                c = j - 1;
                l = i + 1;
                board[i][j] = 0;
                if (r >= 0 && board[r][j] == 1) board[i][j]++;
                if (c >= 0 && board[i][c] == 1) board[i][j]++;
                if (l < MAX_SIZE && board[l][j] == 1) board[i][j]++;
            }
        }

        // Update the board based on the number of neighbors
        for (i = 0; i < MAX_SIZE; i++)
        {
            for (j = 0; j < MAX_SIZE; j++)
            {
                if (board[i][j] < 2) board[i][j] = 0;
                else if (board[i][j] == 2) board[i][j] = 1;
            }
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