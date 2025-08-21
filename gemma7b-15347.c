//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX 9

int main()
{
    int sudoku[MAX][MAX] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    // Randomly fill the sudoku with numbers
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            sudoku[i][j] = rand() % 9 + 1;
        }
    }

    // Print the sudoku
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }

    // Solve the sudoku
    solveSudoku(sudoku);

    // Print the solved sudoku
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void solveSudoku(int sudoku[MAX][MAX])
{
    // Check if the sudoku is solved
    if (isSudokuSolved(sudoku))
    {
        return;
    }

    // Iterate over the sudoku
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            // If the cell is not solved, try all possible numbers
            if (sudoku[i][j] == 0)
            {
                for (int n = 1; n <= MAX; n++)
                {
                    // If the number is not already used in the row, column, or 3x3 box,
                    // and the cell is not already solved, try the number
                    if (isNumberValid(sudoku, i, j, n) && sudoku[i][j] == 0)
                    {
                        sudoku[i][j] = n;
                        solveSudoku(sudoku);
                        sudoku[i][j] = 0;
                    }
                }
            }
        }
    }
}

int isSudokuSolved(int sudoku[MAX][MAX])
{
    // Check if all cells are solved
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            if (sudoku[i][j] == 0)
            {
                return 0;
            }
        }
    }

    return 1;
}

int isNumberValid(int sudoku[MAX][MAX], int i, int j, int n)
{
    // Check if the number is already used in the row
    for (int k = 0; k < MAX; k++)
    {
        if (sudoku[i][k] == n)
        {
            return 0;
        }
    }

    // Check if the number is already used in the column
    for (int l = 0; l < MAX; l++)
    {
        if (sudoku[l][j] == n)
        {
            return 0;
        }
    }

    // Check if the number is already used in the 3x3 box
    int box_i = i / 3;
    int box_j = j / 3;
    for (int m = box_i * 3; m < box_i * 3 + 3; m++)
    {
        for (int n = box_j * 3; n < box_j * 3 + 3; n++)
        {
            if (sudoku[m][n] == n)
            {
                return 0;
            }
        }
    }

    return 1;
}