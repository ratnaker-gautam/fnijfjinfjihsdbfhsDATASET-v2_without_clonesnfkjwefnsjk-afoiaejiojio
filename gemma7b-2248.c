//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX 9

int main()
{
    int sudoku[MAX][MAX] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                              {6, 0, 0, 1, 9, 5, 0, 0, 0},
                              {0, 9, 8, 0, 0, 0, 0, 0, 0},
                              {8, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    solveSudoku(sudoku);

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

void solveSudoku(int **sudoku)
{
    int i, j, k;

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (sudoku[i][j] == 0)
            {
                for (k = 0; k < MAX; k++)
                {
                    if (sudoku[k][j] == 0 && sudoku[i][k] == 0)
                    {
                        sudoku[i][j] = k + 1;
                        solveSudoku(sudoku);
                        sudoku[i][j] = 0;
                    }
                }
            }
        }
    }

    return;
}