//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int sudoku[9][9];
    int i, j, k, count = 0;
    int row[9], col[9], box[9];

    // Initialize the Sudoku board with empty cells
    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 9; j++)
        {
            sudoku[i][j] = 0;
        }
    }

    // Get the Sudoku puzzle from the user
    printf("Enter the Sudoku puzzle (row by row):\n");
    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 9; j++)
        {
            scanf("%d", &sudoku[i][j]);
        }
    }

    // Solve the Sudoku puzzle using backtracking algorithm
    srand(time(0));
    i = rand() % 9;
    j = rand() % 9;
    if (sudoku[i][j] == 0)
    {
        sudoku[i][j] = 1;
        count++;
    }
    while (count < 81)
    {
        k = 0;
        while (k < 9)
        {
            if ((i / 3!= j / 3 && sudoku[i][j] == sudoku[i / 3 * 3 + k / 3][j / 3 * 3 + k / 3]) ||
                (i / 3 == j / 3 && sudoku[i][j] == sudoku[i / 3 * 3 + k / 3][j / 3 * 3 + k / 3 + (k / 3!= 2)]))
            {
                k++;
                continue;
            }
            if (row[sudoku[i][j]] == 0 && col[sudoku[i][j]] == 0 && box[sudoku[i][j] / 3 * 3 + j / 3] == 0)
            {
                row[sudoku[i][j]] = 1;
                col[sudoku[i][j]] = 1;
                box[sudoku[i][j] / 3 * 3 + j / 3] = 1;
                sudoku[i][j] = sudoku[i][j] + 1;
                count++;
            }
            k++;
        }
        i = rand() % 9;
        j = rand() % 9;
        if (sudoku[i][j] == 0)
        {
            sudoku[i][j] = 1;
            count++;
        }
    }

    // Print the solved Sudoku puzzle
    printf("\nSolved Sudoku puzzle:\n");
    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 9; j++)
        {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }

    return 0;
}