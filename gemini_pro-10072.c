//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 9

// Sudoku grid
int grid[N][N];

// Function to print the grid
void printGrid()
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

// Function to check if the grid is valid
int isValidGrid()
{
    // Check each row for duplicates
    for (int i = 0; i < N; i++)
    {
        int row[N] = {0};
        for (int j = 0; j < N; j++)
        {
            if (grid[i][j] != 0 && row[grid[i][j] - 1] == 1)
            {
                return 0;
            }
            else
            {
                row[grid[i][j] - 1] = 1;
            }
        }
    }

    // Check each column for duplicates
    for (int j = 0; j < N; j++)
    {
        int col[N] = {0};
        for (int i = 0; i < N; i++)
        {
            if (grid[i][j] != 0 && col[grid[i][j] - 1] == 1)
            {
                return 0;
            }
            else
            {
                col[grid[i][j] - 1] = 1;
            }
        }
    }

    // Check each 3x3 box for duplicates
    for (int i = 0; i < N; i += 3)
    {
        for (int j = 0; j < N; j += 3)
        {
            int box[N] = {0};
            for (int k = i; k < i + 3; k++)
            {
                for (int l = j; l < j + 3; l++)
                {
                    if (grid[k][l] != 0 && box[grid[k][l] - 1] == 1)
                    {
                        return 0;
                    }
                    else
                    {
                        box[grid[k][l] - 1] = 1;
                    }
                }
            }
        }
    }

    return 1;
}

// Function to solve the grid using backtracking
int solveGrid()
{
    // Find an empty cell
    int row, col;
    for (row = 0; row < N; row++)
    {
        for (col = 0; col < N; col++)
        {
            if (grid[row][col] == 0)
            {
                break;
            }
        }
    }

    // If there are no empty cells, the grid is solved
    if (row == N && col == N)
    {
        return 1;
    }

    // Try all possible values for the empty cell
    for (int value = 1; value <= N; value++)
    {
        // Check if the value is valid for the cell
        if (isValid(value, row, col))
        {
            // Set the value in the cell
            grid[row][col] = value;

            // Recursively solve the grid
            if (solveGrid())
            {
                return 1;
            }

            // If the grid is not solved, reset the cell to 0
            grid[row][col] = 0;
        }
    }

    // If no valid value was found, the grid is not solvable
    return 0;
}

// Function to check if a value is valid for a cell
int isValid(int value, int row, int col)
{
    // Check if the value is already present in the row
    for (int i = 0; i < N; i++)
    {
        if (grid[row][i] == value)
        {
            return 0;
        }
    }

    // Check if the value is already present in the column
    for (int i = 0; i < N; i++)
    {
        if (grid[i][col] == value)
        {
            return 0;
        }
    }

    // Check if the value is already present in the 3x3 box
    int boxRow = row / 3;
    int boxCol = col / 3;
    for (int i = boxRow * 3; i < boxRow * 3 + 3; i++)
    {
        for (int j = boxCol * 3; j < boxCol * 3 + 3; j++)
        {
            if (grid[i][j] == value)
            {
                return 0;
            }
        }
    }

    // The value is valid
    return 1;
}

// Main function
int main()
{
    // Initialize the grid
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            grid[i][j] = 0;
        }
    }

    // Get the input grid from the user
    printf("Enter the Sudoku grid:\n");
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            scanf("%d", &grid[i][j]);
        }
    }

    // Print the original grid
    printf("Original Grid:\n");
    printGrid();

    // Solve the grid
    if (solveGrid())
    {
        // Print the solved grid
        printf("Solved Grid:\n");
        printGrid();
    }
    else
    {
        printf("The grid is not solvable.\n");
    }

    return 0;
}