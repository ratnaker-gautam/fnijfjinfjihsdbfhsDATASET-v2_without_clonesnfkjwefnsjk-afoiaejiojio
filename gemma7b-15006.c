//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define N 9

int main()
{
    int sudoku[N][N] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                           {6, 0, 0, 1, 9, 5, 0, 0, 0},
                           {0, 9, 8, 0, 0, 0, 0, 0, 0},
                           {8, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    // Solver logic
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (sudoku[i][j] == 0)
            {
                for (int k = 0; k < N; k++)
                {
                    if (sudoku[k][j] != 0 && k != i)
                    {
                        int box_num = (i / 3) * 3 + (j / 3) * 3;
                        if (sudoku[k][j] == sudoku[i][box_num])
                        {
                            sudoku[i][j] = sudoku[k][j];
                        }
                    }
                }
            }
        }
    }

    // Print solution
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }

    return 0;
}