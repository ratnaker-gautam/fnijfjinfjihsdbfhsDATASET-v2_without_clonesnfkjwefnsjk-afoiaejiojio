//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int r, c, i, j, k, l, m, n, a[10][10], b[10][10], e[10][10], f[10][10], g[10][10];

    printf("Enter the number of rows and columns:");
    scanf("%d %d", &r, &c);

    printf("Enter the values for matrix A:");
    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
        {
            scanf("%d ", &a[i][j]);
        }
    }

    printf("Enter the values for matrix B:");
    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
        {
            scanf("%d ", &b[i][j]);
        }
    }

    printf("Performing matrix multiplication...\n");

    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
        {
            e[i][j] = 0;
            for(k = 0; k < c; k++)
            {
                for(l = 0; l < c; l++)
                {
                    f[i][j] += a[i][k] * b[k][l] * g[l][j];
                }
            }
        }
    }

    printf("The product of the matrices is:\n");
    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
        {
            printf("%d ", e[i][j]);
        }
        printf("\n");
    }

    return 0;
}