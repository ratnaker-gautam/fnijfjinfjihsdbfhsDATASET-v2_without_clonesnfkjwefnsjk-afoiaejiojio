//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define SUDOKU_SIZE 9

int main()
{
    // Let's party hard and solve this Sudoku puzzle!

    // Declare our grid, a 9x9 array of integers
    int grid[SUDOKU_SIZE][SUDOKU_SIZE];

    // Time to ask for the puzzle input, hooray!
    printf("Input the Sudoku puzzle, row by row, no spaces please!\n");
    for (int i = 0; i < SUDOKU_SIZE; i++)
    {
        for (int j = 0; j < SUDOKU_SIZE; j++)
        {
            scanf("%d", &grid[i][j]);
        }
    }

    // Now, let's set up the recursive function to solve the puzzle!
    int solved = solve_sudoku(grid, 0, 0);

    // Was the puzzle solved successfully? Let's check!
    if (solved)
    {
        printf("Congratulations! We cracked the code!\n");
        print_sudoku(grid); // Let's show off our solved gem!
    }
    else
    {
        printf("Oh no, something's amiss! The puzzle remains unsolved.\n");
    }

    return 0;
}

// And now, the magical recursive function to solve the puzzle!
int solve_sudoku(int grid[][SUDOKU_SIZE], int row, int col)
{
    // Base case: we've reached the end of the grid, yay!
    if (row == SUDOKU_SIZE)
    {
        return 1; // Puzzle solved!
    }

    // If the current cell is already filled, move on to the next one
    if (grid[row][col] != 0)
    {
        return solve_sudoku(grid, row + (col + 1) / SUDOKU_SIZE, (col + 1) % SUDOKU_SIZE);
    }

    // Try filling the current cell with each possible value
    for (int num = 1; num <= SUDOKU_SIZE; num++)
    {
        // Check if the value is valid for the current cell
        if (is_valid(grid, row, col, num))
        {
            // If it's valid, fill the cell and try solving the rest of the grid
            grid[row][col] = num;
            if (solve_sudoku(grid, row + (col + 1) / SUDOKU_SIZE, (col + 1) % SUDOKU_SIZE))
            {
                return 1; // Puzzle solved!
            }
            else
            {
                // If solving the rest of the grid fails, reset the current cell
                grid[row][col] = 0;
            }
        }
    }

    // If no valid value can be found, return false
    return 0;
}

// Let's add a helper function to check if a value is valid for a given cell
int is_valid(int grid[][SUDOKU_SIZE], int row, int col, int num)
{
    // Check if the value is already present in the row
    for (int j = 0; j < SUDOKU_SIZE; j++)
    {
        if (grid[row][j] == num)
        {
            return 0;
        }
    }

    // Check if the value is already present in the column
    for (int i = 0; i < SUDOKU_SIZE; i++)
    {
        if (grid[i][col] == num)
        {
            return 0;
        }
    }

    // Check if the value is already present in the 3x3 box
    int box_row_start = row - row % 3;
    int box_col_start = col - col % 3;
    for (int i = box_row_start; i < box_row_start + 3; i++)
    {
        for (int j = box_col_start; j < box_col_start + 3; j++)
        {
            if (grid[i][j] == num)
            {
                return 0;
            }
        }
    }

    // If all checks pass, the value is valid
    return 1;
}

// Finally, let's print the solved puzzle for all to admire!
void print_sudoku(int grid[][SUDOKU_SIZE])
{
    for (int i = 0; i < SUDOKU_SIZE; i++)
    {
        for (int j = 0; j < SUDOKU_SIZE; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}