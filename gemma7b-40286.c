//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 9

int sudoku_solver(int **grid)
{
    int i, j, k;
    int empty_cells = 0;
    int used_nums[MAX] = {0};

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (grid[i][j] == 0)
            {
                empty_cells++;
            }
        }
    }

    if (empty_cells == 0)
    {
        return 1;
    }

    for (k = 0; k < MAX; k++)
    {
        if (used_nums[k] == 0)
        {
            used_nums[k] = 1;

            for (i = 0; i < MAX; i++)
            {
                for (j = 0; j < MAX; j++)
                {
                    if (grid[i][j] == 0 && grid[i][k] == 0 && grid[k][j] == 0)
                    {
                        grid[i][j] = k + 1;
                        if (sudoku_solver(grid) == 1)
                        {
                            return 1;
                        }
                        else
                        {
                            grid[i][j] = 0;
                        }
                    }
                }
            }

            used_nums[k] = 0;
        }
    }

    return 0;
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

    sudoku_solver(grid);

    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}