//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int a = 10, b = 20, c = 30;
    int matrixA[a][b], matrixB[b][c], result[a][c];

    // Matrix A initialization
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            matrixA[i][j] = i + j;
        }
    }

    // Matrix B initialization
    for (int i = 0; i < b; i++)
    {
        for (int j = 0; j < c; j++)
        {
            matrixB[i][j] = i * j;
        }
    }

    // Multiplication operation
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < c; j++)
        {
            result[i][j] = 0;
            for (int k = 0; k < b; k++)
            {
                result[i][j] += matrixA[i][k] * matrixB[k][j];
            }
        }
    }

    // Matrix display
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < c; j++)
        {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    return 0;
}