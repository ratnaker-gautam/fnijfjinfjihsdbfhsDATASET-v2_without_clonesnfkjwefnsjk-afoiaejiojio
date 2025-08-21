//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int sudoku[9][9] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                           {6, 0, 0, 1, 9, 5, 0, 0, 0},
                           {0, 9, 8, 0, 0, 0, 0, 0, 0},
                           {8, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    solveSudoku(sudoku);

    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            printf("%d ", sudoku[r][c]);
        }
        printf("\n");
    }

    return 0;
}

void solveSudoku(int sudoku[9][9])
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (sudoku[r][c] == 0)
            {
                for (int i = 0; i < 9; i++)
                {
                    if (sudoku[r][i] != 0 && sudoku[i][c] != 0)
                    {
                        if (sudoku[r][i] == sudoku[i][c])
                        {
                            sudoku[r][c] = sudoku[i][c];
                        }
                    }
                }

                if (sudoku[r][c] == 0)
                {
                    sudoku[r][c] = 2;
                }
            }
        }
    }

    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (sudoku[r][c] == 2)
            {
                sudoku[r][c] = 0;
            }
        }
    }
}