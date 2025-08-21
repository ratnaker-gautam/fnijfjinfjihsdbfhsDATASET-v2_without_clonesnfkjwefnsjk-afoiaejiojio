//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("CLS");
    int i, j, k, l, board[10][10] = {{0}};
    board[5][5] = 1;
    board[4][5] = 1;
    board[4][6] = 1;
    board[3][5] = 1;
    board[2][5] = 1;

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            k = 0;
            l = 0;

            if (board[i][j] == 1)
            {
                for (int x = -1; x <= 1; x++)
                {
                    for (int y = -1; y <= 1; y++)
                    {
                        if (board[i + x][j + y] == 1)
                        {
                            k++;
                        }
                    }
                }

                if (k >= 2)
                {
                    board[i][j] = 2;
                }
            }
        }
    }

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}