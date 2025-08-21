//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define MAX 9

int main()
{
    int **grid = (int **)malloc(MAX * MAX * sizeof(int));
    for (int i = 0; i < MAX; i++)
    {
        grid[i] = (int *)malloc(MAX * sizeof(int));
        for (int j = 0; j < MAX; j++)
        {
            grid[i][j] = 0;
        }
    }

    // Puzzle data
    grid[1][4] = 5;
    grid[3][3] = 8;
    grid[5][2] = 6;
    grid[6][4] = 2;
    grid[8][0] = 3;

    // Sudoku solver logic
    int solveSudoku(int **grid)
    {
        for (int i = 0; i < MAX; i++)
        {
            for (int j = 0; j < MAX; j++)
            {
                if (grid[i][j] == 0)
                {
                    for (int k = 0; k < MAX; k++)
                    {
                        if (grid[i][k] != 0 && grid[k][j] != 0 && grid[i][j] == 0)
                        {
                            grid[i][j] = grid[k][j];
                            if (solveSudoku(grid) == 1)
                            {
                                return 1;
                            }
                            else
                            {
                                grid[i][j] = 0;
                            }
                        }
                    }
                    return 0;
                }
            }
        }
        return 1;
    }

    if (solveSudoku(grid) == 1)
    {
        for (int i = 0; i < MAX; i++)
        {
            for (int j = 0; j < MAX; j++)
            {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
    }
    else
    {
        printf("No solution found.");
    }

    return 0;
}