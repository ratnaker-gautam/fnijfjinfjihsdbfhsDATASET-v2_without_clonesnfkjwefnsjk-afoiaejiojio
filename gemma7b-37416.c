//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: portable
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int **a = NULL, **b = NULL, **c = NULL, i = 0, j = 0, k = 0;

    a = (int**)malloc(5 * sizeof(int*));
    for (i = 0; i < 5; i++)
    {
        a[i] = (int*)malloc(5 * sizeof(int));
    }

    b = (int**)malloc(5 * sizeof(int*));
    for (i = 0; i < 5; i++)
    {
        b[i] = (int*)malloc(5 * sizeof(int));
    }

    c = (int**)malloc(5 * sizeof(int*));
    for (i = 0; i < 5; i++)
    {
        c[i] = (int*)malloc(5 * sizeof(int));
    }

    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 5; j++)
        {
            a[i][j] = i + j;
            b[i][j] = 2 * i + j;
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

    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 5; j++)
        {
            free(a[i][j]);
            free(b[i][j]);
            free(c[i][j]);
        }
        free(a[i]);
        free(b[i]);
        free(c[i]);
    }

    free(a);
    free(b);
    free(c);

    return 0;
}