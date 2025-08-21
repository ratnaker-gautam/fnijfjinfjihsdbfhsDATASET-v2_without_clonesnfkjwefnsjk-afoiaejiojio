//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int a[MAX][MAX], b[MAX][MAX], c[MAX][MAX], i, j, k;

    // Matrix A initialization
    for(i = 0; i < MAX; i++)
    {
        for(j = 0; j < MAX; j++)
        {
            a[i][j] = rand() % 10;
        }
    }

    // Matrix B initialization
    for(i = 0; i < MAX; i++)
    {
        for(j = 0; j < MAX; j++)
        {
            b[i][j] = rand() % 10;
        }
    }

    // Matrix C initialization
    for(i = 0; i < MAX; i++)
    {
        for(j = 0; j < MAX; j++)
        {
            c[i][j] = 0;
        }
    }

    // Matrix Operation: Addition
    for(i = 0; i < MAX; i++)
    {
        for(j = 0; j < MAX; j++)
        {
            for(k = 0; k < MAX; k++)
            {
                c[i][j] += a[i][k] + b[k][j];
            }
        }
    }

    // Matrix C display
    for(i = 0; i < MAX; i++)
    {
        for(j = 0; j < MAX; j++)
        {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }

    return 0;
}