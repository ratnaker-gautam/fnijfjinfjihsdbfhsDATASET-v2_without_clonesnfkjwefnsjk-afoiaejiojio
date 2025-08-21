//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int i, j, k, l, n, solved = 0;

    // Generate a Sudoku board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = rand() % 9 + 1;
        }
    }

    // Print the Sudoku board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Solve the Sudoku board
    while (!solved)
    {
        for (k = 0; k < MAX_SIZE; k++)
        {
            for (l = 0; l < MAX_SIZE; l++)
            {
                if (board[k][l] == 0)
                {
                    for (n = 1; n <= 9; n++)
                    {
                        if (is_valid(board, k, l, n))
                        {
                            board[k][l] = n;
                            if (solve(board))
                            {
                                solved = 1;
                            }
                            board[k][l] = 0;
                        }
                    }
                }
            }
        }
    }

    // Print the solved Sudoku board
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

int is_valid(int **board, int i, int j, int n)
{
    // Check if n is valid for the row
    for (int k = 0; k < MAX_SIZE; k++)
    {
        if (board[i][k] == n)
        {
            return 0;
        }
    }

    // Check if n is valid for the column
    for (int l = 0; l < MAX_SIZE; l++)
    {
        if (board[l][j] == n)
        {
            return 0;
        }
    }

    // Check if n is valid for the 3x3 box
    int x = i / 3;
    int y = j / 3;
    for (int r = x * 3; r < x * 3 + 3; r++)
    {
        for (int c = y * 3; c < y * 3 + 3; c++)
        {
            if (board[r][c] == n)
            {
                return 0;
            }
        }
    }

    return 1;
}

int solve(int **board)
{
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            if (board[i][j] == 0)
            {
                return 0;
            }
        }
    }

    return 1;
}