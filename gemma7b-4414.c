//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");
    int x, y, z, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, h, w_x, w_y;
    char board[10][10];
    for (x = 0; x < 10; x++)
    {
        for (y = 0; y < 10; y++)
        {
            board[x][y] = ' ';
        }
    }

    board[5][5] = 'O';
    board[5][6] = 'O';
    board[6][5] = 'O';
    board[6][6] = 'O';

    w_x = 3;
    w_y = 3;

    for (t = 0; t < 2; t++)
    {
        system("clear");
        for (x = 0; x < 10; x++)
        {
            for (y = 0; y < 10; y++)
            {
                printf("%c ", board[x][y]);
            }
            printf("\n");
        }

        for (k = 0; k < w_x; k++)
        {
            for (l = 0; l < w_y; l++)
            {
                if (board[w_x - k][w_y - l] == 'O')
                {
                    board[w_x - k][w_y - l] = 'X';
                }
            }
        }

        w_x++;
        w_y++;
    }

    system("clear");
    for (x = 0; x < 10; x++)
    {
        for (y = 0; y < 10; y++)
        {
            printf("%c ", board[x][y]);
        }
        printf("\n");
    }

    return 0;
}