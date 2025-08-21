//Gemma-7B DATASET v1.0 Category: Data mining ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void main()
{
    int n, i, j, k, l, score, winner = 0, board[MAX][MAX] = {{0}};
    char name[MAX];

    printf("Enter the number of players: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter the name of player %d: ", i + 1);
        scanf("%s", name);

        board[i][0] = name;
    }

    l = 0;
    while (!winner && l < MAX)
    {
        printf("Enter the row and column number for move: ");
        scanf("%d %d", &i, &j);

        if (board[i][j] == 0)
        {
            board[i][j] = l + 1;
            l++;
        }
        else
        {
            printf("Invalid move. Try again.\n");
        }

        for (k = 0; k < n; k++)
        {
            for (j = 0; j < MAX; j++)
            {
                if (board[k][j] == l)
                {
                    printf("%s has won!\n", board[k][0]);
                    winner = 1;
                }
            }
        }
    }

    if (!winner)
    {
        printf("It's a draw!\n");
    }

    return;
}