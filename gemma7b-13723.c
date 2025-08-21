//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define MAX 9

void solveSudoku(int **grid)
{
    int i, j, k, l, found = 0;

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (grid[i][j] == 0)
            {
                for (k = 0; k < MAX; k++)
                {
                    if (grid[k][j] == 0 && grid[i][k] == 0)
                    {
                        grid[i][j] = k + 1;
                        solveSudoku(grid);
                        grid[i][j] = 0;
                    }
                }
                return;
            }
        }
    }

    found = 1;
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (grid[i][j] == 0)
            {
                return;
            }
        }
    }

    if (!found)
    {
        printf("Solved Sudoku!\n");
    }
}

int main()
{
    int grid[MAX][MAX] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                              {6, 0, 0, 1, 9, 5, 0, 0, 0},
                              {0, 9, 8, 0, 0, 0, 0, 0, 0},
                              {8, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    solveSudoku(grid);

    return 0;
}