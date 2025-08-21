//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: decentralized
#include <stdlib.h>
#include <stdio.h>

int main()
{
    int a = rand() % 3;
    int b = rand() % 3;
    int c = rand() % 3;

    printf("The random numbers are: %d, %d, and %d.\n", a, b, c);

    int matrix_a[a][b];
    int matrix_b[b][c];
    int matrix_c[a][c];

    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            matrix_a[i][j] = rand() % 10;
        }
    }

    for (int i = 0; i < b; i++)
    {
        for (int j = 0; j < c; j++)
        {
            matrix_b[i][j] = rand() % 10;
        }
    }

    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < c; j++)
        {
            matrix_c[i][j] = 0;
            for (int k = 0; k < b; k++)
            {
                matrix_c[i][j] += matrix_a[i][k] * matrix_b[k][j];
            }
        }
    }

    printf("The product of the matrices is:\n");

    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < c; j++)
        {
            printf("%d ", matrix_c[i][j]);
        }
        printf("\n");
    }

    return 0;
}