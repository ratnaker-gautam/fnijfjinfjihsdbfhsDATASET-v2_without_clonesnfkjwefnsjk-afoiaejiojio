//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX 9

int main()
{
    int sudoku[MAX][MAX] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    sudoku[2][2] = 5;
    sudoku[4][3] = 3;
    sudoku[6][6] = 1;
    sudoku[8][1] = 4;

    solveSudoku(sudoku);

    printf("The solution to the sudoku puzzle is:\n");
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void solveSudoku(int sudoku[MAX][MAX])
{
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            if (sudoku[i][j] == 0)
            {
                for (int k = 0; k < MAX; k++)
                {
                    if (sudoku[k][j] == 0 && k != i)
                    {
                        sudoku[i][j] = k + 1;
                        if (isValid(sudoku, i, j))
                        {
                            solveSudoku(sudoku);
                            sudoku[i][j] = 0;
                        }
                    }
                }
            }
        }
    }

    return;
}

int isValid(int sudoku[MAX][MAX], int i, int j)
{
    for (int r = 0; r < MAX; r++)
    {
        if (sudoku[r][j] != 0 && sudoku[r][j] == sudoku[i][j])
        {
            return 0;
        }
    }

    for (int c = 0; c < MAX; c++)
    {
        if (sudoku[i][c] != 0 && sudoku[i][c] == sudoku[i][j])
        {
            return 0;
        }
    }

    return 1;
}