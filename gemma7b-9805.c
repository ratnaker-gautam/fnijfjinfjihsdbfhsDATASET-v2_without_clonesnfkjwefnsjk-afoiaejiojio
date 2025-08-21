//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Define a 2x2 matrix A
    int a[2][2] = {{1, 2}, {3, 4}};

    // Define a 2x3 matrix B
    int b[2][3] = {{5, 6, 7}, {8, 9, 10}};

    // Define a 3x3 matrix C
    int c[3][3] = {{11, 12, 13}, {14, 15, 16}, {17, 18, 19}};

    // Transpose matrix A
    int at[2][2] = {{a[0][0], a[0][1]}, {a[1][0], a[1][1]}};

    // Multiply matrix A and matrix B
    int ab[2][3] = {{a[0][0] * b[0][0] + a[0][1] * b[1][0] + a[0][2] * b[2][0],
                           a[0][0] * b[0][1] + a[0][1] * b[1][1] + a[0][2] * b[2][1],
                           a[0][0] * b[0][2] + a[0][1] * b[1][2] + a[0][2] * b[2][2] },

           {a[1][0] * b[0][0] + a[1][1] * b[1][0] + a[1][2] * b[2][0],
                           a[1][0] * b[0][1] + a[1][1] * b[1][1] + a[1][2] * b[2][1],
                           a[1][0] * b[0][2] + a[1][1] * b[1][2] + a[1][2] * b[2][2] }};

    // Print the transposed matrix A
    printf("Transposed matrix A:\n");
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf("%d ", at[i][j]);
        }
        printf("\n");
    }

    // Print the product matrix AB
    printf("Product matrix AB:\n");
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            printf("%d ", ab[i][j]);
        }
        printf("\n");
    }

    return 0;
}