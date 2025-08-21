//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int **a = NULL;
    int **b = NULL;
    int **c = NULL;
    int i, j, k;

    a = (int **)malloc(5 * sizeof(int *));
    for (i = 0; i < 5; i++)
    {
        a[i] = (int *)malloc(5 * sizeof(int));
    }

    b = (int **)malloc(5 * sizeof(int *));
    for (i = 0; i < 5; i++)
    {
        b[i] = (int *)malloc(5 * sizeof(int));
    }

    c = (int **)malloc(5 * sizeof(int *));
    for (i = 0; i < 5; i++)
    {
        c[i] = (int *)malloc(5 * sizeof(int));
    }

    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 5; j++)
        {
            a[i][j] = i + j;
            b[i][j] = 2 * i + 3 * j;
            c[i][j] = a[i][j] + b[i][j];
        }
    }

    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 5; j++)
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