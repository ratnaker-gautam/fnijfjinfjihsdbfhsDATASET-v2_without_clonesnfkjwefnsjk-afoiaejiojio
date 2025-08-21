//Gemma-7B DATASET v1.0 Category: Digital Diary ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int i, j, k, l, m, n, a[10][10], b[10][10], c[10][10], d[10][10], e[10][10];

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            a[i][j] = 0;
            b[i][j] = 0;
            c[i][j] = 0;
            d[i][j] = 0;
            e[i][j] = 0;
        }
    }

    printf("Enter the number of rows and columns:");
    scanf("%d %d", &n, &m);

    printf("Enter the elements of the matrix:");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            scanf("%d ", &a[i][j]);
        }
    }

    printf("The elements of the matrix are:");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", a[i][j]);
        }
    }

    printf("\n");

    // Transpose the matrix
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            b[i][j] = a[j][i];
        }
    }

    printf("The transposed matrix is:");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", b[i][j]);
        }
    }

    printf("\n");

    // Add the two matrices
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            c[i][j] = a[i][j] + b[i][j];
        }
    }

    printf("The sum of the two matrices is:");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", c[i][j]);
        }
    }

    printf("\n");

    // Subtract the two matrices
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            d[i][j] = a[i][j] - b[i][j];
        }
    }

    printf("The difference of the two matrices is:");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", d[i][j]);
        }
    }

    printf("\n");

    // Multiply the two matrices
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            e[i][j] = 0;
            for (k = 0; k < l; k++)
            {
                e[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    printf("The product of the two matrices is:");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%d ", e[i][j]);
        }
    }

    return 0;
}