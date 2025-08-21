//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define MAX 9

int board[MAX][MAX] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0}};

int main()
{
    int i, j, k;

    // Initialize the Sudoku board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            board[i][j] = 0;
        }
    }

    // Solve the sudoku
    sudoku_solver();

    // Print the sudoku solution
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void sudoku_solver()
{
    int i, j, k;

    // Iterate over the Sudoku board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            // Check if the cell is empty
            if (board[i][j] == 0)
            {
                // Iterate over the possible values for the cell
                for (k = 1; k <= MAX; k++)
                {
                    // Check if the value is valid
                    if (valid(i, j, k))
                    {
                        // Set the value of the cell
                        board[i][j] = k;

                        // Recursively solve the Sudoku
                        sudoku_solver();

                        // If the Sudoku is solved, print the solution
                        if (solved())
                        {
                            return;
                        }

                        // Reset the value of the cell
                        board[i][j] = 0;
                    }
                }
            }
        }
    }

    // If no solution is found, return
    return;
}

int valid(int i, int j, int k)
{
    // Check if the value is valid for the row
    for (int l = 0; l < MAX; l++)
    {
        if (board[i][l] == k)
        {
            return 0;
        }
    }

    // Check if the value is valid for the column
    for (int m = 0; m < MAX; m++)
    {
        if (board[m][j] == k)
        {
            return 0;
        }
    }

    // Check if the value is valid for the 3x3 box
    int box_i = i / 3;
    int box_j = j / 3;
    for (int n = box_i * 3; n < box_i * 3 + 3; n++)
    {
        for (int o = box_j * 3; o < box_j * 3 + 3; o++)
        {
            if (board[n][o] == k)
            {
                return 0;
            }
        }
    }

    // The value is valid
    return 1;
}

int solved()
{
    // Check if all cells are filled
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            if (board[i][j] == 0)
            {
                return 0;
            }
        }
    }

    // The Sudoku is solved
    return 1;
}