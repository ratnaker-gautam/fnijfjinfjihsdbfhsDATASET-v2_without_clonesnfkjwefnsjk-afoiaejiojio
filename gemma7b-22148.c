//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 9

int main()
{
    int grid[MAX][MAX] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    time_t start, end;
    start = time(NULL);

    solveSudoku(grid);

    end = time(NULL);

    printf("Time taken: %ld seconds\n", end - start);

    return 0;
}

void solveSudoku(int grid[MAX][MAX])
{
    int i, j, k;
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (grid[i][j] == 0)
            {
                for (k = 0; k < MAX; k++)
                {
                    if (grid[i][k] == 0 && grid[k][j] == 0 && grid[i][j] == 0)
                    {
                        grid[i][j] = k + 1;
                        solveSudoku(grid);
                        grid[i][j] = 0;
                    }
                }
            }
        }
    }

    if (isSolved(grid))
    {
        return;
    }
}

int isSolved(int grid[MAX][MAX])
{
    int i, j, k;
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (grid[i][j] == 0)
            {
                return 0;
            }
        }
    }

    return 1;
}