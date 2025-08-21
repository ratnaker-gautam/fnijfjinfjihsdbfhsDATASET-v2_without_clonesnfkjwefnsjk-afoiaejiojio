//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 9

int grid[SIZE][SIZE];

int is_safe(int row, int col, int num)
{
    for (int i = 0; i < SIZE; i++)
    {
        if (grid[row][i] == num)
        {
            return 0;
        }
        if (grid[i][col] == num)
        {
            return 0;
        }
    }

    int box_row = row / 3;
    int box_col = col / 3;

    for (int i = box_row * 3; i < box_row * 3 + 3; i++)
    {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++)
        {
            if (grid[i][j] == num)
            {
                return 0;
            }
        }
    }

    return 1;
}

int solve_sudoku(int row, int col)
{
    if (row == SIZE - 1 && col == SIZE)
    {
        return 1;
    }

    if (col == SIZE)
    {
        row++;
        col = 0;
    }

    if (grid[row][col] != 0)
    {
        return solve_sudoku(row, col + 1);
    }

    for (int num = 1; num <= SIZE; num++)
    {
        if (is_safe(row, col, num))
        {
            grid[row][col] = num;

            if (solve_sudoku(row, col + 1))
            {
                return 1;
            }

            grid[row][col] = 0;
        }
    }

    return 0;
}

void print_sudoku()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    // Grid to be solved
    int grid[SIZE][SIZE] = {
        {3, 0, 6, 5, 0, 8, 4, 0, 1},
        {5, 2, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 0, 0, 3, 1},
        {0, 0, 3, 0, 1, 0, 0, 8, 0},
        {9, 0, 0, 8, 6, 3, 0, 0, 5},
        {0, 5, 0, 0, 9, 0, 6, 0, 0},
        {1, 3, 0, 0, 0, 0, 2, 5, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {4, 0, 5, 2, 0, 6, 3, 0, 0},
    };

    if (solve_sudoku(0, 0))
    {
        printf("Sudoku solved successfully!\n");
        print_sudoku();
    }
    else
    {
        printf("Sudoku cannot be solved.\n");
    }

    return 0;
}