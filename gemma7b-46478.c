//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Sudoku board
int sudoku[9][9] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 0, 0},
    {8, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 4},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}};

// Function to check if a number is safe to place in a cell
int isSafe(int row, int col, int num)
{
    // Check if the number is already used in the row
    for (int i = 0; i < 9; i++)
    {
        if (sudoku[row][i] == num)
        {
            return 0;
        }
    }

    // Check if the number is already used in the column
    for (int j = 0; j < 9; j++)
    {
        if (sudoku[j][col] == num)
        {
            return 0;
        }
    }

    // Check if the number is already used in the 3x3 box
    int boxRow = row / 3;
    int boxCol = col / 3;
    for (int i = boxRow * 3; i < boxRow * 3 + 3; i++)
    {
        for (int j = boxCol * 3; j < boxCol * 3 + 3; j++)
        {
            if (sudoku[i][j] == num)
            {
                return 0;
            }
        }
    }

    // If the number is not used, return 1
    return 1;
}

// Function to solve the Sudoku puzzle
void solveSudoku()
{
    // Iterate over the Sudoku board
    for (int row = 0; row < 9; row++)
    {
        for (int col = 0; col < 9; col++)
        {
            // If the cell is empty, search for a safe number
            if (sudoku[row][col] == 0)
            {
                for (int num = 1; num <= 9; num++)
                {
                    // If the number is safe, place it in the cell
                    if (isSafe(row, col, num))
                    {
                        sudoku[row][col] = num;
                        solveSudoku();
                        sudoku[row][col] = 0;
                    }
                }
            }
        }
    }
}

int main()
{
    solveSudoku();

    // Print the Sudoku board
    for (int row = 0; row < 9; row++)
    {
        for (int col = 0; col < 9; col++)
        {
            printf("%d ", sudoku[row][col]);
        }
        printf("\n");
    }

    return 0;
}