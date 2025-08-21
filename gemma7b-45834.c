//Gemma-7B DATASET v1.0 Category: Table Game ; Style: Alan Turing
#include <stdio.h>

int main()
{
    int i, j, k, l, n, m, a[10], b[10], c[10], d[10];

    n = 5;
    m = 3;

    for (i = 0; i < n; i++)
    {
        a[i] = 0;
        b[i] = 0;
        c[i] = 0;
        d[i] = 0;
    }

    for (k = 0; k < m; k++)
    {
        for (l = 0; l < n; l++)
        {
            a[l] = a[l] + 1;
            b[l] = b[l] + 1;
            c[l] = c[l] + 1;
            d[l] = d[l] + 1;
        }
    }

    for (i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }

    printf("\n");

    for (i = 0; i < n; i++)
    {
        printf("%d ", b[i]);
    }

    printf("\n");

    for (i = 0; i < n; i++)
    {
        printf("%d ", c[i]);
    }

    printf("\n");

    for (i = 0; i < n; i++)
    {
        printf("%d ", d[i]);
    }

    return 0;
}