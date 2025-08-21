//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int puzzle[16] = {
        5, 3, 0, 0,
        6, 0, 0, 1,
        0, 9, 8, 0,
        0, 0, 0, 0,
    };

    int solution[16] = {
        2, 4, 1, 3,
        6, 5, 7, 1,
        8, 9, 3, 4,
        1, 7, 4, 9,
    };

    solveSudoku(puzzle);

    if (compareSudoku(puzzle, solution) == 0)
    {
        printf("The puzzle has been solved.\n");
    }
    else
    {
        printf("The puzzle has not been solved.\n");
    }

    return 0;
}

void solveSudoku(int *puzzle)
{
    int i, j, k;
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            if (puzzle[i * 4 + j] == 0)
            {
                for (k = 0; k < 4; k++)
                {
                    if (puzzle[k * 4 + j] != 0 && k != i)
                    {
                        if (puzzle[k * 4 + j] == puzzle[i * 4 + j])
                        {
                            puzzle[i * 4 + j] = 0;
                        }
                    }
                }
                puzzle[i * 4 + j] = 1;
                solveSudoku(puzzle);
                puzzle[i * 4 + j] = 0;
            }
        }
    }
}

int compareSudoku(int *puzzle, int *solution)
{
    int i, j;
    for (i = 0; i < 16; i++)
    {
        if (puzzle[i] != solution[i])
        {
            return 1;
        }
    }
    return 0;
}