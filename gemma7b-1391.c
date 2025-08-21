//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: curious
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int grid[9][9] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    // Shuffle the grid
    shuffle(grid);

    // Solve the sudoku
    solveSudoku(grid);

    // Print the solution
    printSudoku(grid);

    return 0;
}

void shuffle(int **grid)
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            grid[i][j] = rand() % 9 + 1;
        }
    }
}

void solveSudoku(int **grid)
{
    // Recursively solve the sudoku
    solveSudokuHelper(grid, 0, 0);
}

void solveSudokuHelper(int **grid, int i, int j)
{
    // If the grid is complete, return
    if (i == 8 && j == 8)
    {
        return;
    }

    // If the cell is already solved, move to the next cell
    if (grid[i][j] != 0)
    {
        solveSudokuHelper(grid, i + 1, j);
        return;
    }

    // Iterate over the possible numbers for the cell
    for (int n = 1; n <= 9; n++)
    {
        // If the number is not used in the row, column, or 3x3 box,
        // and the cell is not already solved, set the number and move to the next cell
        if (isAvailable(grid, i, j, n) && grid[i][j] == 0)
        {
            grid[i][j] = n;
            solveSudokuHelper(grid, i + 1, j);
            grid[i][j] = 0;
        }
    }
}

void printSudoku(int **grid)
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int isAvailable(int **grid, int i, int j, int n)
{
    // Check if the number is used in the row
    for (int k = 0; k < 9; k++)
    {
        if (grid[i][k] == n)
        {
            return 0;
        }
    }

    // Check if the number is used in the column
    for (int l = 0; l < 9; l++)
    {
        if (grid[l][j] == n)
        {
            return 0;
        }
    }

    // Check if the number is used in the 3x3 box
    int x = i / 3;
    int y = j / 3;
    for (int r = x * 3; r < x * 3 + 3; r++)
    {
        for (int c = y * 3; c < y * 3 + 3; c++)
        {
            if (grid[r][c] == n)
            {
                return 0;
            }
        }
    }

    return 1;
}