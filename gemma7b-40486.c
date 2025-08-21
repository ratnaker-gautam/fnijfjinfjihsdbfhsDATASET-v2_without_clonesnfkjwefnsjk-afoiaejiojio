//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int x, y, z, i, j, k, l, m, n, o, p, q;

    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            board[x][y] = rand() % 2;
        }
    }

    printf("Game of Life Simulation:\n");

    for (k = 0; k < 10; k++)
    {
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                n = 0;
                m = 0;
                o = 0;
                p = 0;
                q = 0;

                if (i > 0)
                {
                    n = board[i - 1][j];
                }

                if (i < 19)
                {
                    m = board[i + 1][j];
                }

                if (j > 0)
                {
                    o = board[i][j - 1];
                }

                if (j < 19)
                {
                    p = board[i][j + 1];
                }

                if (board[i][j] == 1 && (n + m + o + p) < 2)
                {
                    board[i][j] = 0;
                }

                if (board[i][j] == 0 && (n + m + o + p) == 2)
                {
                    board[i][j] = 1;
                }
            }
        }

        printf("Generation %d:\n", k + 1);

        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                printf("%d ", board[i][j]);
            }

            printf("\n");
        }

        printf("\n");
    }

    return 0;
}