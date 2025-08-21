//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: funny
#include <stdio.h>
#include <stdlib.h>

int main()
{

    int a = 3, b = 4, c = 5, d = 6;
    int matrix_a[a][b], matrix_b[c][d], result[a][b][c][d];

    // Initializing the matrices
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            matrix_a[i][j] = rand() % 10;
        }
    }

    for (int i = 0; i < c; i++)
    {
        for (int j = 0; j < d; j++)
        {
            matrix_b[i][j] = rand() % 10;
        }
    }

    // Performing the matrix operation
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            for (int k = 0; k < c; k++)
            {
                for (int l = 0; l < d; l++)
                {
                    result[i][j][k][l] = 0;
                    for (int m = 0; m < b; m++)
                    {
                        for (int n = 0; n < d; n++)
                        {
                            result[i][j][k][l] += matrix_a[i][m] * matrix_b[m][n] * 2;
                        }
                    }
                }
            }
        }
    }

    // Printing the result
    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            for (int k = 0; k < c; k++)
            {
                for (int l = 0; l < d; l++)
                {
                    printf("%d ", result[i][j][k][l]);
                }
                printf("\n");
            }
        }
    }

    return 0;
}