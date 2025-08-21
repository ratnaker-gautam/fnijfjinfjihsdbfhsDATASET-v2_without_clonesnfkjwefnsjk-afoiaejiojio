//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int **a = NULL, **b = NULL, **c = NULL;
    int n = 3, m = 2, p = 4;

    a = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
    {
        a[i] = (int*)malloc(m * sizeof(int));
    }

    b = (int**)malloc(p * sizeof(int*));
    for (int i = 0; i < p; i++)
    {
        b[i] = (int*)malloc(m * sizeof(int));
    }

    c = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
    {
        c[i] = (int*)malloc(p * sizeof(int));
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            a[i][j] = 2 * i + j;
        }
    }

    for (int i = 0; i < p; i++)
    {
        for (int j = 0; j < m; j++)
        {
            b[i][j] = 3 * i - j;
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < p; j++)
        {
            c[i][j] = a[i][j] + b[i][j];
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < p; j++)
        {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }

    free(a);
    free(b);
    free(c);

    return 0;
}