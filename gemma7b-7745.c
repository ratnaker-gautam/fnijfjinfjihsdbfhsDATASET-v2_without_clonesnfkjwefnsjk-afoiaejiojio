//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int **a = NULL;
    int **b = NULL;
    int **c = NULL;
    int i = 0;

    a = (int **)malloc(sizeof(int *) * 5);
    for (i = 0; i < 5; i++)
    {
        a[i] = (int *)malloc(sizeof(int) * 5);
    }

    b = (int **)malloc(sizeof(int *) * 5);
    for (i = 0; i < 5; i++)
    {
        b[i] = (int *)malloc(sizeof(int) * 5);
    }

    c = (int **)malloc(sizeof(int *) * 5);
    for (i = 0; i < 5; i++)
    {
        c[i] = (int *)malloc(sizeof(int) * 5);
    }

    for (i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            a[i][j] = i + j;
            b[i][j] = 2 * i + j;
            c[i][j] = 3 * i + 2 * j;
        }
    }

    for (i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", a[i][j]);
            printf("%d ", b[i][j]);
            printf("%d ", c[i][j]);
            printf("\n");
        }
    }

    for (i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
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