//Gemma-7B DATASET v1.0 Category: Data mining ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 100

void main()
{
    int i, j, k, l, n, m, a[MAX][MAX], b[MAX][MAX], c[MAX][MAX], d[MAX][MAX], e[MAX][MAX];

    n = m = 0;

    printf("Enter the number of rows: ");
    scanf("%d", &n);

    printf("Enter the number of columns: ");
    scanf("%d", &m);

    a[n][m] = 0;
    b[n][m] = 0;
    c[n][m] = 0;
    d[n][m] = 0;
    e[n][m] = 0;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("Enter the value for a[%d][%d]: ", i, j);
            scanf("%d", &a[i][j]);
        }
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            b[i][j] = a[i][j] * 2;
            c[i][j] = a[i][j] + 10;
            d[i][j] = a[i][j] - 5;
            e[i][j] = a[i][j] * 3;
        }
    }

    printf("The values of b[][] are: ");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", b[i][j]);
        }
        printf("\n");
    }

    printf("The values of c[][] are: ");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }

    printf("The values of d[][] are: ");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", d[i][j]);
        }
        printf("\n");
    }

    printf("The values of e[][] are: ");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", e[i][j]);
        }
        printf("\n");
    }

    return 0;
}