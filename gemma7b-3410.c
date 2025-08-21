//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int i, j, x, y, z, k, l, m, n, o, p, q, r, s, t, u, v, w, h, w_s, w_n;
    char board[20][20];

    // Initialize the board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = '-';
        }
    }

    // Place the seeds
    board[5][5] = 'o';
    board[10][10] = 'o';
    board[15][15] = 'o';

    // Simulate life
    for (k = 0; k < 10; k++)
    {
        for (l = 0; l < 20; l++)
        {
            for (m = 0; m < 20; m++)
            {
                // Count the neighbors
                w_s = 0;
                w_n = 0;
                if (l - 1 >= 0) w_s++;
                if (l + 1 < 20) w_n++;
                if (m - 1 >= 0) w_s++;
                if (m + 1 < 20) w_n++;

                // Apply the rules
                if (board[l][m] == 'o' && (w_s < 2 || w_n < 2)) board[l][m] = '-';
                else if (board[l][m] == '-' && (w_s >= 2 || w_n >= 2)) board[l][m] = 'o';
            }
        }
    }

    // Print the board
    for (n = 0; n < 20; n++)
    {
        for (o = 0; o < 20; o++)
        {
            printf("%c ", board[n][o]);
        }
        printf("\n");
    }

    return 0;
}