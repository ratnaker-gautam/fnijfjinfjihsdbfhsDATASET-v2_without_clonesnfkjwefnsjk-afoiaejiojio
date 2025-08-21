//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Define a Sudoku board
int sudoku[9][9] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                       {6, 0, 0, 1, 9, 5, 0, 0, 0},
                       {0, 9, 8, 0, 0, 0, 0, 0, 0},
                       {8, 0, 0, 0, 0, 0, 0, 0, 0},
                       {0, 0, 0, 0, 0, 0, 0, 0, 4},
                       {0, 0, 0, 0, 0, 0, 0, 0, 0},
                       {0, 0, 0, 0, 0, 0, 0, 0, 0},
                       {0, 0, 0, 0, 0, 0, 0, 0, 0},
                       {0, 0, 0, 0, 0, 0, 0, 0, 0}};

// Function to check if a number is valid for a Sudoku cell
int is_valid(int r, int c, int n)
{
    // Check row
    for (int i = 0; i < 9; i++)
    {
        if (sudoku[r][i] == n)
            return 0;
    }

    // Check column
    for (int i = 0; i < 9; i++)
    {
        if (sudoku[i][c] == n)
            return 0;
    }

    // Check box
    int box_r = r / 3;
    int box_c = c / 3;
    for (int i = box_r * 3; i < box_r * 3 + 3; i++)
    {
        for (int j = box_c * 3; j < box_c * 3 + 3; j++)
        {
            if (sudoku[i][j] == n)
                return 0;
        }
    }

    return 1;
}

// Function to solve the Sudoku puzzle
void solve_sudoku()
{
    // Iterate over the Sudoku board
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            // If the cell is empty, search for a valid number
            if (sudoku[r][c] == 0)
            {
                for (int n = 1; n <= 9; n++)
                {
                    // Check if the number is valid
                    if (is_valid(r, c, n))
                    {
                        // If the number is valid, set it in the cell
                        sudoku[r][c] = n;

                        // Recursively solve the Sudoku puzzle
                        solve_sudoku();

                        // If the puzzle is solved, print the solution
                        if (sudoku[r][c] != 0)
                            printf("%d ", sudoku[r][c]);

                        // If the puzzle is not solved, reset the cell to 0
                        sudoku[r][c] = 0;
                    }
                }
            }
        }
    }
}

int main()
{
    solve_sudoku();

    return 0;
}