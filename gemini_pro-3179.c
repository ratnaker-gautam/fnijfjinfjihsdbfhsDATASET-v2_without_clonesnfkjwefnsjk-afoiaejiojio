//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define N 9

int grid[N][N];
int solved = 0;

int is_safe(int row, int col, int num)
{
    for (int i = 0; i < N; i++)
    {
        if (grid[row][i] == num || grid[i][col] == num)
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
    if (row == N - 1 && col == N)
    {
        solved = 1;
        return 1;
    }

    if (col == N)
    {
        row++;
        col = 0;
    }

    if (grid[row][col] != 0)
    {
        return solve_sudoku(row, col + 1);
    }

    for (int num = 1; num <= N; num++)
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
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    // Initialize the grid with the given values
    grid[0][0] = 5;
    grid[0][1] = 3;
    grid[0][4] = 7;
    grid[1][0] = 6;
    grid[1][3] = 1;
    grid[1][4] = 9;
    grid[1][5] = 5;
    grid[2][1] = 9;
    grid[2][2] = 8;
    grid[2][7] = 1;
    grid[3][0] = 1;
    grid[3][2] = 3;
    grid[3][6] = 4;
    grid[4][3] = 5;
    grid[4][5] = 2;
    grid[4][8] = 9;
    grid[5][4] = 6;
    grid[5][6] = 1;
    grid[5][7] = 3;
    grid[6][0] = 4;
    grid[6][3] = 8;
    grid[6][5] = 3;
    grid[6][8] = 5;
    grid[7][0] = 7;
    grid[7][1] = 2;
    grid[7][4] = 1;
    grid[7][7] = 6;
    grid[8][2] = 6;
    grid[8][6] = 2;
    grid[8][7] = 7;

    // Solve the Sudoku
    solve_sudoku(0, 0);

    // Print the solved Sudoku
    if (solved)
    {
        print_sudoku();
    }
    else
    {
        printf("No solution found\n");
    }

    return 0;
}