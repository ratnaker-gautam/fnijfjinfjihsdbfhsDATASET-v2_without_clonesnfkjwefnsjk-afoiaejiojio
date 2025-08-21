//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define N 9

int sudoku[N][N] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0}};

void solveSudoku()
{
    int i, j, k;
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
        {
            if (sudoku[i][j] == 0)
            {
                for (k = 0; k < N; k++)
                {
                    if (sudoku[i][k] == 0 && sudoku[k][j] == 0 && sudoku[i][j] == 0)
                    {
                        sudoku[i][j] = k + 1;
                        solveSudoku();
                        sudoku[i][j] = 0;
                    }
                }
            }
        }
    }

    if (sudoku[0][0] == N && sudoku[0][1] == N && sudoku[0][2] == N)
    {
        printf("Solution:\n");
        for (i = 0; i < N; i++)
        {
            for (j = 0; j < N; j++)
            {
                printf("%d ", sudoku[i][j]);
            }
            printf("\n");
        }
    }
}

int main()
{
    solveSudoku();
    return 0;
}