//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int **a = NULL;
    int **b = NULL;
    int i, j, k;
    int n, m, o;

    n = 5;
    m = 3;
    o = 2;

    a = (int **)malloc(n * sizeof(int *));
    for (i = 0; i < n; i++)
    {
        a[i] = (int *)malloc(m * sizeof(int));
    }

    b = (int **)malloc(o * sizeof(int *));
    for (i = 0; i < o; i++)
    {
        b[i] = (int *)malloc(m * sizeof(int));
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            a[i][j] = i + j;
        }
    }

    for (i = 0; i < o; i++)
    {
        for (j = 0; j < m; j++)
        {
            b[i][j] = a[i][j] * 2;
        }
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }

    for (i = 0; i < o; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", b[i][j]);
        }
        printf("\n");
    }

    free(a);
    free(b);

    return 0;
}