//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 9

int sudoku[MAX][MAX][MAX] = {{{0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}}
};

void solveSudoku()
{
    int i, j, k;

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            for (k = 0; k < MAX; k++)
            {
                if (sudoku[i][j][k] == 0)
                {
                    sudoku[i][j][k] = 1;
                    if (validSudoku())
                    {
                        solveSudoku();
                        sudoku[i][j][k] = 0;
                    }
                }
            }
        }
    }

    if (validSudoku())
    {
        printf("Solution:\n");
        for (i = 0; i < MAX; i++)
        {
            for (j = 0; j < MAX; j++)
            {
                for (k = 0; k < MAX; k++)
                {
                    printf("%d ", sudoku[i][j][k]);
                }
                printf("\n");
            }
        }
    }
    else
    {
        printf("No solution found.\n");
    }
}

int validSudoku()
{
    int i, j, k, num, count;

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            count = 0;
            for (k = 0; k < MAX; k++)
            {
                if (sudoku[i][j][k] != 0)
                {
                    num = sudoku[i][j][k];
                    if (count++ == num)
                    {
                        return 0;
                    }
                }
            }
        }
    }

    return 1;
}

int main()
{
    solveSudoku();

    return 0;
}