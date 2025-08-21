//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9

int sudoku_solve(int **grid, int n)
{
    if (n == 0)
    {
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (grid[i][j] == 0)
            {
                for (int k = 0; k < n; k++)
                {
                    if (grid[k][j] == 0 && k != i)
                    {
                        grid[i][j] = k + 1;
                        if (sudoku_solve(grid, n - 1) == 1)
                        {
                            return 1;
                        }
                        grid[i][j] = 0;
                    }
                }
            }
        }
    }

    return 0;
}

int main()
{
    int grid[N][N] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                           {6, 0, 0, 1, 9, 5, 0, 0, 0},
                           {0, 9, 8, 0, 0, 0, 0, 0, 0},
                           {8, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    sudoku_solve(grid, N);

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}