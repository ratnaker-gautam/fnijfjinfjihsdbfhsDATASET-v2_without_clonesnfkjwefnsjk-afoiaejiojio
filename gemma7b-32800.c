//Gemma-7B DATASET v1.0 Category: Greedy Algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

void main()
{
    int i, j, k, n, m, a[MAX], b[MAX], c[MAX], d[MAX], e[MAX], f[MAX];
    n = m = 0;
    a[n] = b[n] = c[n] = d[n] = e[n] = f[n] = 0;

    printf("Enter the number of transactions: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter the amount of money for transaction %d: ", i + 1);
        scanf("%d", &m);

        a[n] = m;
        n++;
    }

    for (i = 0; i < n; i++)
    {
        c[i] = a[i] - b[i];
    }

    for (i = 0; i < n; i++)
    {
        if (c[i] > 0)
        {
            d[i] = 1;
        }
    }

    for (i = 0; i < n; i++)
    {
        if (d[i] == 1)
        {
            e[i] = c[i];
        }
    }

    printf("The total amount of money stolen is: ");
    for (i = 0; i < n; i++)
    {
        if (e[i] > 0)
        {
            f[i] = e[i];
            m = m + f[i];
        }
    }

    printf("%d", m);

    return 0;
}