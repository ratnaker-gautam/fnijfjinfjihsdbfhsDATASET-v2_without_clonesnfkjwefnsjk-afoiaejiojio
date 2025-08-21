//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;

    printf("Enter the dimensions of the first matrix:");
    scanf("%d %d", &a, &b);

    printf("Enter the dimensions of the second matrix:");
    scanf("%d %d", &c, &d);

    int **pMatrix = (int **)malloc(a * sizeof(int *));
    for(i = 0; i < a; i++)
    {
        pMatrix[i] = (int *)malloc(b * sizeof(int));
    }

    int **qMatrix = (int **)malloc(c * sizeof(int *));
    for(i = 0; i < c; i++)
    {
        qMatrix[i] = (int *)malloc(d * sizeof(int));
    }

    printf("Enter the elements of the first matrix:");
    for(i = 0; i < a; i++)
    {
        for(j = 0; j < b; j++)
        {
            scanf("%d ", &pMatrix[i][j]);
        }
    }

    printf("Enter the elements of the second matrix:");
    for(i = 0; i < c; i++)
    {
        for(j = 0; j < d; j++)
        {
            scanf("%d ", &qMatrix[i][j]);
        }
    }

    int **rMatrix = (int **)malloc((a + c) * sizeof(int *));
    for(i = 0; i < a + c; i++)
    {
        rMatrix[i] = (int *)malloc((b + d) * sizeof(int));
    }

    // Matrix Multiplication
    for(i = 0; i < a; i++)
    {
        for(j = 0; j < b; j++)
        {
            for(k = 0; k < c; k++)
            {
                rMatrix[i][j] += pMatrix[i][k] * qMatrix[k][j];
            }
        }
    }

    printf("The product of the two matrices is:");
    for(i = 0; i < a + c; i++)
    {
        for(j = 0; j < b + d; j++)
        {
            printf("%d ", rMatrix[i][j]);
        }
        printf("\n");
    }

    free(pMatrix);
    free(qMatrix);
    free(rMatrix);

    return 0;
}