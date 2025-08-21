//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: Alan Turing
#include <stdio.h>

void solve_sudoku(int **grid)
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            if (grid[i][j] == 0)
            {
                for (int k = 0; k < 9; k++)
                {
                    if (grid[i][k] != 0 && grid[k][j] != 0)
                    {
                        if (grid[i][k] == grid[k][j])
                        {
                            grid[i][j] = grid[k][j];
                            solve_sudoku(grid);
                            grid[i][j] = 0;
                        }
                    }
                }
            }
        }
    }

    return;
}

int main()
{
    int grid[9][9] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                           {6, 0, 0, 1, 9, 5, 0, 0, 0},
                           {0, 9, 8, 0, 0, 0, 0, 0, 0},
                           {8, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 4},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    solve_sudoku(grid);

    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}