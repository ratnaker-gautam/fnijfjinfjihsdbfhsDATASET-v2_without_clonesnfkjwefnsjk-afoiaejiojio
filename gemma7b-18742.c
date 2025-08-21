//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main()
{
    int a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;

    // Create a 3x3 matrix
    int **matrix = (int **)malloc(3 * sizeof(int *));
    for (i = 0; i < 3; i++)
    {
        matrix[i] = (int *)malloc(3 * sizeof(int));
    }

    // Populate the matrix
    matrix[0][0] = 1;
    matrix[0][1] = 2;
    matrix[0][2] = 3;
    matrix[1][0] = 4;
    matrix[1][1] = 5;
    matrix[1][2] = 6;
    matrix[2][0] = 7;
    matrix[2][1] = 8;
    matrix[2][2] = 9;

    // Transpose the matrix
    int **transpose = (int **)malloc(3 * sizeof(int *));
    for (i = 0; i < 3; i++)
    {
        transpose[i] = (int *)malloc(3 * sizeof(int));
    }

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            transpose[i][j] = matrix[j][i];
        }
    }

    // Print the transposed matrix
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            printf("%d ", transpose[i][j]);
        }
        printf("\n");
    }

    free(matrix);
    free(transpose);

    return 0;
}