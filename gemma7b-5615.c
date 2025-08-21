//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: systematic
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

    // Place the initial numbers
    sudoku[0][0] = 5;
    sudoku[1][2] = 3;
    sudoku[2][4] = 8;
    sudoku[3][0] = 4;
    sudoku[4][1] = 6;
    sudoku[5][2] = 2;
    sudoku[6][3] = 9;
    sudoku[7][0] = 1;
    sudoku[8][4] = 7;

    // Solve the sudoku
    solveSudoku(sudoku);

    // Print the solution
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
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            if (sudoku[i][j] == 0)
            {
                for (int k = 0; k < MAX; k++)
                {
                    if (sudoku[i][k] == 0 && sudoku[k][j] == 0)
                    {
                        sudoku[i][j] = k + 1;
                        solveSudoku(sudoku);
                        sudoku[i][j] = 0;
                    }
                }
            }
        }
    }

    return;
}