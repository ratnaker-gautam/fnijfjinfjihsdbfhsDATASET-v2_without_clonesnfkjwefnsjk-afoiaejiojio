//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: Romeo and Juliet
#include <stdio.h>

int main()
{
    int a = 5, b = 6, c = 7;
    int matrixA[] = {1, 2, 3, 4, 5};
    int matrixB[] = {6, 7, 8, 9, 10};
    int matrixC[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Matrix Addition
    int matrixD[] = {matrixA[0] + matrixB[0], matrixA[1] + matrixB[1], matrixA[2] + matrixB[2],
        matrixA[3] + matrixB[3], matrixA[4] + matrixB[4]
    };

    // Matrix Multiplication
    int matrixE[] = {matrixA[0] * matrixB[0], matrixA[0] * matrixB[1], matrixA[0] * matrixB[2],
        matrixA[1] * matrixB[0], matrixA[1] * matrixB[1], matrixA[1] * matrixB[2],
        matrixA[2] * matrixB[0], matrixA[2] * matrixB[1], matrixA[2] * matrixB[2]
    };

    // Print Matrices
    printf("Matrix A:\n");
    for (int i = 0; i < 5; i++)
    {
        printf("%d ", matrixA[i]);
    }

    printf("\nMatrix B:\n");
    for (int i = 0; i < 5; i++)
    {
        printf("%d ", matrixB[i]);
    }

    printf("\nMatrix C:\n");
    for (int i = 0; i < 10; i++)
    {
        printf("%d ", matrixC[i]);
    }

    printf("\nMatrix D (Addition):\n");
    for (int i = 0; i < 5; i++)
    {
        printf("%d ", matrixD[i]);
    }

    printf("\nMatrix E (Multiplication):\n");
    for (int i = 0; i < 9; i++)
    {
        printf("%d ", matrixE[i]);
    }

    return 0;
}