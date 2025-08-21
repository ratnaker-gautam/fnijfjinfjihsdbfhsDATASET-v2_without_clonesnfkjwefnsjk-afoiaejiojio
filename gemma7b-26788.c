//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[10][10] = {{0}};
    int x, y, i, j, k, l, m, n;

    for (x = 0; x < 10; x++)
    {
        for (y = 0; y < 10; y++)
        {
            board[x][y] = rand() % 2;
        }
    }

    printf("Here is your paranoid Game of Life board:\n");
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    k = 0;
    l = 0;
    m = 0;
    n = 0;

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            n = board[i][j] + k;
            k = n % 2;
            l = n / 2;
            m = board[i][j] - l;
            board[i][j] = m;
        }
    }

    printf("Here is the paranoid Game of Life board after one iteration:\n");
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