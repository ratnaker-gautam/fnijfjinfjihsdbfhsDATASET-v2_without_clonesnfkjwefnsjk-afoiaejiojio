//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int sudoku[9][9] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 0, 0},
        {8, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    sudoku_solver(sudoku);

    printf("The solution to the sudoku is:\n");
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            printf("%d ", sudoku[r][c]);
        }
        printf("\n");
    }

    return 0;
}

void sudoku_solver(int **sudoku)
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (sudoku[r][c] == 0)
            {
                for (int n = 0; n < 9; n++)
                {
                    if (sudoku[r][n] != 0 && sudoku[n][c] != 0 && sudoku[r][c] != sudoku[n][c])
                    {
                        sudoku[r][c] = sudoku[n][c];
                        sudoku_solver(sudoku);
                        sudoku[r][c] = 0;
                    }
                }
            }
        }
    }

    return;
}