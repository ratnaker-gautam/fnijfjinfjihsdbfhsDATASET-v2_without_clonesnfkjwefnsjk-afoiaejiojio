//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int **board = (int **)malloc(sizeof(int *) * 9);
    for (int i = 0; i < 9; i++)
    {
        board[i] = (int *)malloc(sizeof(int) * 9);
        for (int j = 0; j < 9; j++)
        {
            board[i][j] = 0;
        }
    }

    board[0][0] = 5;
    board[1][2] = 6;
    board[2][4] = 1;
    board[3][5] = 3;
    board[4][6] = 4;
    board[5][7] = 2;
    board[6][8] = 7;
    board[7][0] = 8;
    board[8][1] = 9;

    solveSudoku(board);

    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    free(board);

    return 0;
}

void solveSudoku(int **board)
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            if (board[i][j] == 0)
            {
                for (int k = 0; k < 9; k++)
                {
                    if (board[k][j] != 0 && board[i][k] != 0 && board[k][j] == board[i][j])
                    {
                        board[i][j] = board[k][j];
                        solveSudoku(board);
                        board[i][j] = 0;
                    }
                }
            }
        }
    }

    return;
}