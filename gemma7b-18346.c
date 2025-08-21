//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

    // Generate a random Sudoku
    srand(time(NULL));
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            sudoku[i][j] = rand() % MAX + 1;
        }
    }

    // Solve the Sudoku
    solveSudoku(sudoku);

    // Print the solved Sudoku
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
    // Check if the Sudoku is solved
    if (isSolved(sudoku))
    {
        return;
    }

    // Iterate over the Sudoku
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            // If the cell is not solved and the row, column, and 3x3 box are all clear
            if (sudoku[i][j] == 0 && isCellClear(sudoku, i, j))
            {
                // Iterate over the possible values for the cell
                for (int k = 1; k <= MAX; k++)
                {
                    // If the value is not already used in the row, column, or box
                    if (isValid(sudoku, i, j, k))
                    {
                        // Set the cell to the value
                        sudoku[i][j] = k;

                        // Recursively solve the Sudoku
                        solveSudoku(sudoku);

                        // If the Sudoku is solved, return
                        if (isSolved(sudoku))
                        {
                            return;
                        }

                        // Reset the cell to 0
                        sudoku[i][j] = 0;
                    }
                }
            }
        }
    }

    // If the Sudoku is not solved, return
    return;
}

int isSolved(int sudoku[MAX][MAX])
{
    // Check if all the cells are solved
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

    // The Sudoku is solved
    return 1;
}

int isCellClear(int sudoku[MAX][MAX], int i, int j)
{
    // Check if the cell is clear in the row
    for (int k = 0; k < MAX; k++)
    {
        if (sudoku[i][k] == sudoku[i][j])
        {
            return 0;
        }
    }

    // Check if the cell is clear in the column
    for (int l = 0; l < MAX; l++)
    {
        if (sudoku[l][j] == sudoku[i][j])
        {
            return 0;
        }
    }

    // Check if the cell is clear in the box
    int boxI = i / 3;
    int boxJ = j / 3;
    for (int m = boxI * 3; m < boxI * 3 + 3; m++)
    {
        for (int n = boxJ * 3; n < boxJ * 3 + 3; n++)
        {
            if (sudoku[m][n] == sudoku[i][j])
            {
                return 0;
            }
        }
    }

    // The cell is clear
    return 1;
}

int isValid(int sudoku[MAX][MAX], int i, int j, int k)
{
    // Check if the value is already used in the row
    for (int l = 0; l < MAX; l++)
    {
        if (sudoku[i][l] == k)
        {
            return 0;
        }
    }

    // Check if the value is already used in the column
    for (int m = 0; m < MAX; m++)
    {
        if (sudoku[m][j] == k)
        {
            return 0;
        }
    }

    // Check if the value is already used in the box
    int boxI = i / 3;
    int boxJ = j / 3;
    for (int n = boxI * 3; n < boxI * 3 + 3; n++)
    {
        for (int m = boxJ * 3; m < boxJ * 3 + 3; m++)
        {
            if (sudoku[n][m] == k)
            {
                return 0;
            }
        }
    }

    // The value is valid
    return 1;
}