//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main()
{
    int a[5][5] = {{1, 2, 3, 4, 5},
                          {6, 7, 8, 9, 10},
                          {11, 12, 13, 14, 15},
                          {16, 17, 18, 19, 20},
                          {21, 22, 23, 24, 25}};

    int b[3][3] = {{1, 2, 3},
                          {4, 5, 6},
                          {7, 8, 9}};

    int c[2][2] = {{1, 2},
                          {3, 4}};

    int d[2][2] = {{1, 2},
                          {3, 4}};

    int e[2][2] = {{1, 2},
                          {3, 4}};

    int f[2][2] = {{1, 2},
                          {3, 4}};

    // The Matrix Reloaded...
    printf("The Matrix Reloaded...\n\n");

    // Transpose of a
    printf("Transpose of a:\n");
    int ta[5][5] = {};
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            ta[j][i] = a[i][j];
        }
    }
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", ta[i][j]);
        }
        printf("\n");
    }

    // Matrix Multiplication of ab
    printf("Matrix Multiplication of ab:\n");
    int mb[3][3] = {};
    int i, j, k;
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            for (k = 0; k < 3; k++)
            {
                mb[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            printf("%d ", mb[i][j]);
        }
        printf("\n");
    }

    // Matrix Addition of cd
    printf("Matrix Addition of cd:\n");
    int mc[2][2] = {};
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            mc[i][j] = c[i][j] + d[i][j];
        }
    }
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            printf("%d ", mc[i][j]);
        }
        printf("\n");
    }

    // Matrix Subtraction of ef
    printf("Matrix Subtraction of ef:\n");
    int me[2][2] = {};
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            me[i][j] = e[i][j] - f[i][j];
        }
    }
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            printf("%d ", me[i][j]);
        }
        printf("\n");
    }

    return 0;
}