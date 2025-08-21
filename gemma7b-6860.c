//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define MAX 9

int main()
{
    int board[MAX][MAX] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int i, j, k, l, m, n, temp, isSolved = 0;

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (board[i][j] == 0)
            {
                for (k = 0; k < MAX; k++)
                {
                    for (l = 0; l < MAX; l++)
                    {
                        if (k != i && l != j && board[k][l] == board[i][j])
                        {
                            temp = board[i][j];
                            board[i][j] = 0;
                            board[k][l] = temp;
                            if (solveSudoku(board) == 1)
                            {
                                isSolved = 1;
                                break;
                            }
                            board[k][l] = temp;
                            board[i][j] = temp;
                        }
                    }
                }
            }
        }
    }

    if (isSolved)
    {
        printf("The Sudoku solution:\n");
        for (i = 0; i < MAX; i++)
        {
            for (j = 0; j < MAX; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    }
    else
    {
        printf("No solution found.");
    }

    return 0;
}

int solveSudoku(int **board)
{
    int i, j, k, l, m, n, temp, isSolved = 0;

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (board[i][j] == 0)
            {
                for (k = 0; k < MAX; k++)
                {
                    for (l = 0; l < MAX; l++)
                    {
                        if (k != i && l != j && board[k][l] == board[i][j])
                        {
                            temp = board[i][j];
                            board[i][j] = 0;
                            board[k][l] = temp;
                            if (solveSudoku(board) == 1)
                            {
                                isSolved = 1;
                                break;
                            }
                            board[k][l] = temp;
                            board[i][j] = temp;
                        }
                    }
                }
            }
        }
    }

    return isSolved;
}