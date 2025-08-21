//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: creative
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int a = 12, b = 3, c = 4;
    int matrix_a[a][b], matrix_b[b][c], result_matrix[a][c];

    // Filling the matrix_a with random numbers
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            matrix_a[i][j] = rand() % 10;
        }
    }

    // Filling the matrix_b with random numbers
    for (int i = 0; i < b; i++)
    {
        for (int j = 0; j < c; j++)
        {
            matrix_b[i][j] = rand() % 10;
        }
    }

    // Multiplying the matrix_a and matrix_b
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < c; j++)
        {
            result_matrix[i][j] = 0;
            for (int k = 0; k < b; k++)
            {
                result_matrix[i][j] += matrix_a[i][k] * matrix_b[k][j];
            }
        }
    }

    // Printing the result_matrix
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < c; j++)
        {
            printf("%d ", result_matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}