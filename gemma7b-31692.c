//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int size = MAX_SIZE;
    int x, y, i, j, seed;

    // Initialize the random number generator
    srand(time(NULL));

    // Create the initial board
    for (i = 0; i < size; i++)
    {
        for (j = 0; j < size; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Simulate the percolations
    while (!winner(board, size))
    {
        // Get the player's move
        printf("Enter your move (x, y): ");
        scanf("%d %d", &x, &y);

        // Validate the move
        if (x < 0 || x >= size || y < 0 || y >= size)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Make the move
        board[x][y] = 1;

        // Simulate the percolations
        for (i = 0; i < size; i++)
        {
            for (j = 0; j < size; j++)
            {
                if (board[i][j] == 1 && board[i][j] != -1)
                {
                    board[i][j] = -1;
                    percolation(board, size, i, j);
                }
            }
        }
    }

    // Print the winner
    winner(board, size);

    return 0;
}

int percolation(int board[MAX_SIZE][MAX_SIZE], int size, int x, int y)
{
    int i, j;

    // Check if the cell is already wet or if it's a boundary cell
    if (board[x][y] == -1 || board[x][y] == 0)
    {
        return 0;
    }

    // Mark the cell as wet
    board[x][y] = -1;

    // Check the four adjacent cells
    for (i = x - 1; i <= x + 1; i++)
    {
        for (j = y - 1; j <= y + 1; j++)
        {
            // If the adjacent cell is not wet and it's not a boundary cell, make it wet
            if (board[i][j] == 0 && i >= 0 && i < size && j >= 0 && j < size)
            {
                percolation(board, size, i, j);
            }
        }
    }

    return 1;
}

int winner(int board[MAX_SIZE][MAX_SIZE], int size)
{
    int i, j;

    // Check if the player has won
    for (i = 0; i < size; i++)
    {
        // Check if the player has won in a row
        for (j = 0; j < size; j++)
        {
            if (board[i][j] == 1 && board[i][j] == board[i][0] && board[i][j] == board[i][size - 1])
            {
                return 1;
            }
        }

        // Check if the player has won in a column
        for (j = 0; j < size; j++)
        {
            if (board[j][0] == 1 && board[j][0] == board[j][size - 1] && board[j][0] == board[0][j])
            {
                return 1;
            }
        }
    }

    // If the player has not won, return 0
    return 0;
}