//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9

int main()
{
    int grid[MAX_SIZE][MAX_SIZE] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    srand(time(NULL));

    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            grid[i][j] = rand() % 9 + 1;
        }
    }

    solveSudoku(grid);

    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void solveSudoku(int **grid)
{
    if (sudokuSolved(grid))
    {
        return;
    }

    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            if (grid[i][j] == 0)
            {
                for (int k = 1; k <= MAX_SIZE; k++)
                {
                    if (isValid(grid, i, j, k))
                    {
                        grid[i][j] = k;
                        solveSudoku(grid);
                        grid[i][j] = 0;
                    }
                }
            }
        }
    }
}

int sudokuSolved(int **grid)
{
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            if (grid[i][j] == 0)
            {
                return 0;
            }
        }
    }

    return 1;
}

int isValid(int **grid, int i, int j, int k)
{
    // Row validation
    for (int l = 0; l < MAX_SIZE; l++)
    {
        if (grid[i][l] == k)
        {
            return 0;
        }
    }

    // Column validation
    for (int m = 0; m < MAX_SIZE; m++)
    {
        if (grid[m][j] == k)
        {
            return 0;
        }
    }

    // 3x3 box validation
    int box_i = i / 3;
    int box_j = j / 3;
    for (int n = box_i * 3; n < box_i * 3 + 3; n++)
    {
        for (int o = box_j * 3; o < box_j * 3 + 3; o++)
        {
            if (grid[n][o] == k)
            {
                return 0;
            }
        }
    }

    return 1;
}