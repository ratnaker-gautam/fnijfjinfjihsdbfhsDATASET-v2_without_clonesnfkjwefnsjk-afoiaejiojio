//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: complete
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int a[1][1] = { { 1 } };
    int b[2][2] = {{ 2, 3 }, { 4, 5 } };
    int c[2][2] = {{ 0, 0 }, { 0, 0 } };

    printf("Original Array A:\n");
    for (int i = 0; i < 1; i++)
    {
        for (int j = 0; j < 1; j++)
        {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }

    printf("Original Array B:\n");
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf("%d ", b[i][j]);
        }
        printf("\n");
    }

    printf("Multiplication of Array A and B:\n");
    int r = 2;
    int c_rows = 2;
    int c_cols = 2;
    matrixMultiplication(a, b, c, r, c_rows, c_cols);

    for (int i = 0; i < c_rows; i++)
    {
        for (int j = 0; j < c_cols; j++)
        {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void matrixMultiplication(int **a, int **b, int **c, int r, int c_rows, int c_cols)
{
    for (int i = 0; i < c_rows; i++)
    {
        for (int j = 0; j < c_cols; j++)
        {
            c[i][j] = 0;
            for (int k = 0; k < r; k++)
            {
                c[i][j] += a[k][0] * b[0][k] * c[i][j] / 100;
            }
        }
    }
}