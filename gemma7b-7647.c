//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: happy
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

    // Generate the sudoku puzzle
    sudoku[0][0] = 5;
    sudoku[0][2] = 3;
    sudoku[0][4] = 4;
    sudoku[1][0] = 6;
    sudoku[1][1] = 9;
    sudoku[1][3] = 1;
    sudoku[2][0] = 9;
    sudoku[2][2] = 2;
    sudoku[2][5] = 4;
    sudoku[3][1] = 8;
    sudoku[3][4] = 3;
    sudoku[4][0] = 1;
    sudoku[4][2] = 6;
    sudoku[4][4] = 9;
    sudoku[5][0] = 3;
    sudoku[5][2] = 5;
    sudoku[5][4] = 2;
    sudoku[6][0] = 2;
    sudoku[6][1] = 4;
    sudoku[6][3] = 6;
    sudoku[7][1] = 1;
    sudoku[7][2] = 8;
    sudoku[7][4] = 3;
    sudoku[8][1] = 9;
    sudoku[8][2] = 6;
    sudoku[8][4] = 1;

    // Solve the sudoku puzzle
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
                    if (sudoku[i][k] == 0 && sudoku[k][j] == 0 && sudoku[i][k] != sudoku[k][j])
                    {
                        sudoku[i][j] = sudoku[k][j] + 1;
                        solveSudoku(sudoku);
                        sudoku[i][j] = 0;
                    }
                }
            }
        }
    }

    return;
}