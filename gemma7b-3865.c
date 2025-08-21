//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int x, y, z, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, h, w_h, b_w, alive = 0;
    char board[20][20];

    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            board[x][y] = '-';
        }
    }

    board[5][5] = 'o';
    board[5][6] = 'o';
    board[6][5] = 'o';
    board[6][6] = 'o';

    w_h = 3;
    b_w = 2;

    while (alive)
    {
        for (i = 0; i < w_h; i++)
        {
            for (j = 0; j < b_w; j++)
            {
                k = i + 1;
                l = j + 1;

                if (board[k][l] == 'o')
                {
                    alive = 1;
                }
            }
        }

        for (i = 0; i < w_h; i++)
        {
            for (j = 0; j < b_w; j++)
            {
                k = i + 1;
                l = j + 1;

                if (board[k][l] == '-' && (board[k][l-1] == 'o' || board[k-1][l] == 'o' || board[k][l+1] == 'o' || board[k+1][l] == 'o'))
                {
                    board[k][l] = 'o';
                    alive = 1;
                }
            }
        }

        if (alive == 0)
        {
            break;
        }

        system("clear");

        for (i = 0; i < w_h; i++)
        {
            for (j = 0; j < b_w; j++)
            {
                printf("%c ", board[i][j]);
            }

            printf("\n");
        }

        sleep(1);
    }

    return 0;
}