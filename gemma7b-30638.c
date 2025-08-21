//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int sudoku[9][9] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                           {6, 0, 0, 1, 9, 5, 0, 0, 0},
                           {0, 9, 8, 0, 0, 0, 0, 0, 0},
                           {8, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 4},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int i, j, k, l, m, n, count = 0;
    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 9; j++)
        {
            if (sudoku[i][j] == 0)
            {
                count++;
            }
        }
    }

    if (count != 0)
    {
        for (k = 0; k < 9; k++)
        {
            for (l = 0; l < 9; l++)
            {
                if (sudoku[k][l] == 0)
                {
                    for (m = 0; m < 9; m++)
                    {
                        for (n = 0; n < 9; n++)
                        {
                            if (sudoku[m][n] != 0 && (k == m || l == n || (m / 3) == (n / 3)))
                            {
                                int flag = 0;
                                for (int o = 0; o < 9; o++)
                                {
                                    if (sudoku[o][n] == sudoku[m][n] && o != m)
                                    {
                                        flag = 1;
                                    }
                                }
                                if (flag == 0)
                                {
                                    sudoku[k][l] = sudoku[m][n];
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 9; j++)
        {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }

    return 0;
}