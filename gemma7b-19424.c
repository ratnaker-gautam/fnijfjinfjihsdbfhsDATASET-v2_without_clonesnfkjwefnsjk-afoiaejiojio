//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: shocked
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

    time_t t = time(NULL);
    srand(t);

    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            board[i][j] = rand() % 9 + 1;
        }
    }

    int solved = sudoku(board);

    if (solved)
    {
        printf("Congratulations! You have solved the Sudoku puzzle.\n");

        for (int i = 0; i < MAX; i++)
        {
            for (int j = 0; j < MAX; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    }
    else
    {
        printf("Sorry, but I could not solve the Sudoku puzzle.\n");
    }

    return 0;
}

int sudoku(int **board)
{
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            if (board[i][j] == 0)
            {
                for (int k = 0; k < MAX; k++)
                {
                    for (int l = 0; l < MAX; l++)
                    {
                        if (board[k][l] != 0 && k != i && l != j)
                        {
                            if (board[k][l] == board[i][j])
                            {
                                return 0;
                            }
                        }
                    }
                }

                board[i][j] = 1 + rand() % 9;
                if (sudoku(board))
                {
                    return 1;
                }
                else
                {
                    board[i][j] = 0;
                }
            }
        }
    }

    return 0;
}