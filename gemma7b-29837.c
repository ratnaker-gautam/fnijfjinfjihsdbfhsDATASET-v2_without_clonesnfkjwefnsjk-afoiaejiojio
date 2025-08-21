//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 9

int main()
{
    int board[MAX][MAX] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int i, j, k, num, attempts = 0;

    srand(time(NULL));

    // Generate a random Sudoku board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            board[i][j] = rand() % 9 + 1;
        }
    }

    // Solve the Sudoku board
    while (!sudoku_solver(board))
    {
        attempts++;
    }

    // Print the solved Sudoku board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Print the number of attempts
    printf("Number of attempts: %d\n", attempts);

    return 0;
}

int sudoku_solver(int **board)
{
    int i, j, k, num, found = 0;

    // Check if the board is solved
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (board[i][j] == 0)
            {
                found = 1;
            }
        }
    }

    // If the board is not solved, choose a random number and try again
    if (found)
    {
        for (i = 0; i < MAX; i++)
        {
            for (j = 0; j < MAX; j++)
            {
                if (board[i][j] == 0)
                {
                    num = rand() % 9 + 1;
                    if (!valid(board, num, i, j))
                    {
                        board[i][j] = num;
                        sudoku_solver(board);
                    }
                }
            }
        }
    }

    return found;
}

int valid(int **board, int num, int i, int j)
{
    int r, c, g;

    // Check row
    for (r = 0; r < MAX; r++)
    {
        if (board[r][j] == num)
        {
            return 0;
        }
    }

    // Check column
    for (c = 0; c < MAX; c++)
    {
        if (board[i][c] == num)
        {
            return 0;
        }
    }

    // Check grid
    for (g = 0; g < 3; g++)
    {
        for (r = 0; r < 3; r++)
        {
            for (c = 0; c < 3; c++)
            {
                if (board[r][c] == num)
                {
                    return 0;
                }
            }
        }
    }

    return 1;
}