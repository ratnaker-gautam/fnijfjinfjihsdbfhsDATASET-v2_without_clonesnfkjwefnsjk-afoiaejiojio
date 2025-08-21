//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 9

int sudoku_solve(int **grid, int size)
{
    if (size == MAX_SIZE)
    {
        return 1;
    }

    for (int r = 0; r < size; r++)
    {
        for (int c = 0; c < size; c++)
        {
            if (grid[r][c] == 0)
            {
                for (int n = 1; n <= size; n++)
                {
                    if (sudoku_solve(grid, size) && grid[r][c] != n)
                    {
                        grid[r][c] = n;
                        if (sudoku_solve(grid, size))
                        {
                            return 1;
                        }
                        grid[r][c] = 0;
                    }
                }
                return 0;
            }
        }
    }

    return 0;
}

int main()
{
    int grid[MAX_SIZE][MAX_SIZE] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                              {6, 0, 1, 9, 5, 0, 3, 0, 0},
                              {0, 9, 8, 0, 0, 0, 0, 0, 0},
                              {8, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    sudoku_solve(grid, MAX_SIZE);

    for (int r = 0; r < MAX_SIZE; r++)
    {
        for (int c = 0; c < MAX_SIZE; c++)
        {
            printf("%d ", grid[r][c]);
        }
        printf("\n");
    }

    return 0;
}