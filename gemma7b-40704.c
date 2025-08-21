//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define SUDO_SIZE 9

int sudoku_solve(int **sudoku, int idx)
{
    if (idx == SUDO_SIZE * SUDO_SIZE)
    {
        return 1;
    }

    for (int i = 0; i < SUDO_SIZE; i++)
    {
        if (sudoku[idx / SUDO_SIZE][i] == 0)
        {
            sudoku[idx / SUDO_SIZE][i] = 1;
            if (sudoku_solve(sudoku, idx + 1) == 1)
            {
                return 1;
            }
            sudoku[idx / SUDO_SIZE][i] = 0;
        }
    }

    return 0;
}

int main()
{
    int sudoku[SUDO_SIZE][SUDO_SIZE] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                              {6, 0, 0, 1, 9, 5, 0, 0, 0},
                              {0, 9, 8, 0, 0, 0, 0, 0, 0},
                              {8, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 4},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    if (sudoku_solve(sudoku, 0) == 1)
    {
        for (int i = 0; i < SUDO_SIZE; i++)
        {
            for (int j = 0; j < SUDO_SIZE; j++)
            {
                printf("%d ", sudoku[i][j]);
            }
            printf("\n");
        }
    } else
    {
        printf("No solution found.");
    }

    return 0;
}