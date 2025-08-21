//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: random
#include <stdio.h>
#define M_H 3
#define M_W 2
#define M_S 6 // size of matrix

int main(void)
{
    // Variables
    int m1[M_H][M_W] = {{1, 2}, {3, 4}, {5, 6}};
    int m2[M_H][M_W] = {{7, 8}, {9, 10}, {11, 12}};
    int mres[M_H][M_W];

    // Addition
    printf("Addition:\n");
    for (int i = 0; i < M_H; ++i)
    {
        for (int j = 0; j < M_W; ++j)
        {
            mres[i][j] = m1[i][j] + m2[i][j];
            printf("%d ", mres[i][j]);
        }
        printf("\n");
    }

    // Subtraction
    printf("Subtraction:\n");
    for (int i = 0; i < M_H; ++i)
    {
        for (int j = 0; j < M_W; ++j)
        {
            mres[i][j] = m1[i][j] - m2[i][j];
            printf("%d ", mres[i][j]);
        }
        printf("\n");
    }

    // Multiplication
    printf("Multiplication:\n");
    for (int i = 0; i < M_H; ++i)
    {
        for (int j = 0; j < M_W; ++j)
        {
            mres[i][j] = 0;
            for (int k = 0; k < M_W; ++k)
                mres[i][j] += m1[i][k] * m2[k][j];
            printf("%d ", mres[i][j]);
        }
        printf("\n");
    }

    // Transpose
    printf("Transpose of m1:\n");
    for (int i = 0; i < M_W; ++i)
    {
        for (int j = 0; j < M_H; ++j)
        {
            printf("%d ", m1[j][i]);
        }
        printf("\n");
    }

    // Vector-Matrix Multiplication
    int v[M_W] = {3, 2};
    int vres[M_H];
    printf("Vector-Matrix Multiplication:\n");
    for (int i = 0; i < M_H; ++i)
    {
        vres[i] = 0;
        for (int j = 0; j < M_W; ++j)
            vres[i] += m1[i][j] * v[j];
        printf("%d\n", vres[i]);
    }

    return 0;
}