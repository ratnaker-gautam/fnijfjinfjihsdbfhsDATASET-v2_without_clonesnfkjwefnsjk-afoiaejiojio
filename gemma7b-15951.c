//Gemma-7B DATASET v1.0 Category: Math exercise ; Style: careful
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int n, i, j, k, l, m, p, q, r, t, x, y;

    printf("Enter the number of test cases:");
    scanf("%d", &t);

    for (l = 0; l < t; l++)
    {
        printf("Enter the number of players:");
        scanf("%d", &n);

        printf("Enter the number of moves:");
        scanf("%d", &m);

        int a[n];
        for (i = 0; i < n; i++)
        {
            printf("Enter the initial position of player %d:", i + 1);
            scanf("%d", &a[i]);
        }

        int b[m];
        for (i = 0; i < m; i++)
        {
            printf("Enter the move of player %d:", i + 1);
            scanf("%d", &b[i]);
        }

        int winner = 0;
        for (i = 0; i < m; i++)
        {
            for (j = 0; j < n; j++)
            {
                if (a[j] + b[i] == 0)
                {
                    winner = 1;
                    break;
                }
            }
        }

        if (winner)
        {
            printf("Player %d won.\n", winner);
        }
        else
        {
            printf("No winner.\n");
        }
    }

    return 0;
}