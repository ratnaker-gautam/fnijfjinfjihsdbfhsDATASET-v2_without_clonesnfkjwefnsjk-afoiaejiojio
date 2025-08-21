//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 9

int main()
{
    int board[MAX][MAX] = {
        { 5, 3, 0, 0, 7, 0, 0, 0, 0 },
        { 6, 0, 0, 1, 9, 5, 0, 0, 0 },
        { 0, 9, 8, 0, 0, 0, 0, 0, 0 },
        { 8, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 }
    };

    // Paranoid Sudoku Solver

    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            if (board[i][j] == 0)
            {
                // Check if the number is already used in the row
                for (int k = 0; k < MAX; k++)
                {
                    if (board[k][j] == board[i][j] && k != i)
                    {
                        board[i][j] = -1;
                    }
                }

                // Check if the number is already used in the column
                for (int l = 0; l < MAX; l++)
                {
                    if (board[i][l] == board[i][j] && l != j)
                    {
                        board[i][j] = -1;
                    }
                }

                // Check if the number is already used in the 3x3 box
                int box_i = (i / 3) * 3;
                int box_j = (j / 3) * 3;
                for (int m = box_i; m < box_i + 3; m++)
                {
                    for (int n = box_j; n < box_j + 3; n++)
                    {
                        if (board[m][n] == board[i][j] && m != i && n != j)
                        {
                            board[i][j] = -1;
                        }
                    }
                }

                if (board[i][j] != -1)
                {
                    board[i][j] = 2;
                }
            }
        }
    }

    // Print the solved board
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}