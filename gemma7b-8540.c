//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main()
{
    int i, j, k, l, m, n, a[100], b[100], c[100], d[100];
    a[0] = 1;
    a[1] = 1;
    a[2] = 1;
    a[3] = 1;
    a[4] = 1;
    a[5] = 1;

    b[0] = 2;
    b[1] = 2;
    b[2] = 2;
    b[3] = 2;
    b[4] = 2;
    b[5] = 2;

    c[0] = 3;
    c[1] = 3;
    c[2] = 3;
    c[3] = 3;
    c[4] = 3;
    c[5] = 3;

    d[0] = 4;
    d[1] = 4;
    d[2] = 4;
    d[3] = 4;
    d[4] = 4;
    d[5] = 4;

    n = 6;
    m = 6;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            k = a[i] + b[j];
            c[i] = k;
            d[j] = k;
        }
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", c[i]);
        }
        printf("\n");
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", d[j]);
        }
        printf("\n");
    }

    return 0;
}