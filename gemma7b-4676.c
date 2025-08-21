//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int board[20][20] = {{0}};
    int i, j, k, l, r, c;

    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    printf("Starting board:\n");
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    printf("Checking for suspicious activity...\n");
    for (k = 0; k < 5; k++)
    {
        for (l = 0; l < 5; l++)
        {
            r = k - 1;
            c = l - 1;
            if (board[r][c] == 1 && board[r][c] != board[k][l])
            {
                board[k][l] = 0;
            }
        }
    }

    printf("New board after suspicious activity:**\n");
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}