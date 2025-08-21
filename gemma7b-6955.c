//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int **a = NULL;
    int **b = NULL;
    int **c = NULL;
    int i, j, k;

    a = (int**)malloc(10 * sizeof(int*));
    for(i = 0; i < 10; i++)
    {
        a[i] = (int*)malloc(10 * sizeof(int));
    }

    b = (int**)malloc(20 * sizeof(int*));
    for(i = 0; i < 20; i++)
    {
        b[i] = (int*)malloc(20 * sizeof(int));
    }

    c = (int**)malloc(30 * sizeof(int*));
    for(i = 0; i < 30; i++)
    {
        c[i] = (int*)malloc(30 * sizeof(int));
    }

    for(i = 0; i < 10; i++)
    {
        for(j = 0; j < 10; j++)
        {
            a[i][j] = i + j;
        }
    }

    for(i = 0; i < 20; i++)
    {
        for(j = 0; j < 20; j++)
        {
            b[i][j] = i + j;
        }
    }

    for(i = 0; i < 30; i++)
    {
        for(j = 0; j < 30; j++)
        {
            c[i][j] = i + j;
        }
    }

    for(i = 0; i < 10; i++)
    {
        for(j = 0; j < 10; j++)
        {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }

    for(i = 0; i < 20; i++)
    {
        for(j = 0; j < 20; j++)
        {
            printf("%d ", b[i][j]);
        }
        printf("\n");
    }

    for(i = 0; i < 30; i++)
    {
        for(j = 0; j < 30; j++)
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