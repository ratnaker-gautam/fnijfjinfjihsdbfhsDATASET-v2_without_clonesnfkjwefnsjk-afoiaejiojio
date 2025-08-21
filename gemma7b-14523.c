//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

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

    // Shocking Algorithm Starts Here

    board[4][2] = 5;
    board[3][5] = 3;
    board[5][0] = 9;
    board[2][8] = 1;
    board[6][6] = 6;

    for (int r = 0; r < MAX; r++)
    {
        for (int c = 0; c < MAX; c++)
        {
            if (board[r][c] == 0)
            {
                board[r][c] = 2;
            }
        }
    }

    int flag = 0;

    for (int r = 0; r < MAX; r++)
    {
        for (int c = 0; c < MAX; c++)
        {
            if (board[r][c] == 2)
            {
                int rowSum = 0, colSum = 0, boxSum = 0;

                // Calculate Row Sum
                for (int i = 0; i < MAX; i++)
                {
                    if (board[r][i] != 0)
                    {
                        rowSum += board[r][i];
                    }
                }

                // Calculate Column Sum
                for (int j = 0; j < MAX; j++)
                {
                    if (board[j][c] != 0)
                    {
                        colSum += board[j][c];
                    }
                }

                // Calculate Box Sum
                int boxStartR = r / 3 * 3;
                int boxStartC = c / 3 * 3;
                for (int i = boxStartR; i < boxStartR + 3; i++)
                {
                    for (int j = boxStartC; j < boxStartC + 3; j++)
                    {
                        if (board[i][j] != 0)
                        {
                            boxSum += board[i][j];
                        }
                    }
                }

                if (rowSum != 9 || colSum != 9 || boxSum != 9)
                {
                    flag = 1;
                }
            }
        }
    }

    if (flag == 0)
    {
        printf("Congratulations! You have solved the Sudoku!\n");
    }
    else
    {
        printf("Sorry, but your Sudoku solution is incorrect.\n");
    }

    return 0;
}