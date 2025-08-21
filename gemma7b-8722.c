//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: peaceful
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

    // Solver Logic

    // Loop over the Sudoku board
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            // Check if the cell is empty
            if (sudoku[i][j] == 0)
            {
                // Iterate over the possible values for the cell
                for (int k = 1; k <= MAX; k++)
                {
                    // Check if the value is valid
                    if (valid(sudoku, i, j, k))
                    {
                        // Set the value of the cell
                        sudoku[i][j] = k;

                        // Recursively solve the Sudoku
                        if (solve(sudoku) == 1)
                        {
                            // The Sudoku is solved
                            printf("Sudoku solution:\n");
                            print(sudoku);
                            return 0;
                        }

                        // Reset the value of the cell
                        sudoku[i][j] = 0;
                    }
                }
            }
        }
    }

    // The Sudoku is not solved
    printf("No solution found.\n");
    return 0;
}

int valid(int **sudoku, int i, int j, int k)
{
    // Check if the value is valid for the row
    for (int l = 0; l < MAX; l++)
    {
        if (sudoku[i][l] == k)
        {
            return 0;
        }
    }

    // Check if the value is valid for the column
    for (int m = 0; m < MAX; m++)
    {
        if (sudoku[m][j] == k)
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
            if (sudoku[n][o] == k)
            {
                return 0;
            }
        }
    }

    // The value is valid
    return 1;
}

int solve(int **sudoku)
{
    // Check if the Sudoku is solved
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

void print(int **sudoku)
{
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}