//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define MAX 9

int sudoku_solve(int **board)
{
    for (int r = 0; r < MAX; r++)
    {
        for (int c = 0; c < MAX; c++)
        {
            if (board[r][c] == 0)
            {
                for (int n = 0; n < MAX; n++)
                {
                    if (board[r][n] == 0 && board[n][c] == 0 && board[r][c] == 0)
                    {
                        board[r][c] = n + 1;
                        if (sudoku_solve(board) == 1)
                        {
                            return 1;
                        }
                        board[r][c] = 0;
                    }
                }
                return 0;
            }
        }
    }

    return 1;
}

int main()
{
    int board[MAX][MAX] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                              {6, 0, 0, 1, 9, 5, 0, 0, 0},
                              {0, 9, 8, 0, 0, 0, 0, 0, 0},
                              {8, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    if (sudoku_solve(board) == 1)
    {
        for (int r = 0; r < MAX; r++)
        {
            for (int c = 0; c < MAX; c++)
            {
                printf("%d ", board[r][c]);
            }
            printf("\n");
        }
    }

    return 0;
}