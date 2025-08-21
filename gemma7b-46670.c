//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: funny
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Define a 2x2 matrix
    int matrix[2][2] = {{1, 2}, {3, 4}};

    // Print the original matrix
    printf("Original matrix:\n");
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Transpose the matrix
    int transpose[2][2] = {{matrix[0][0], matrix[0][1]}, {matrix[1][0], matrix[1][1]}};

    // Print the transposed matrix
    printf("Transposed matrix:\n");
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf("%d ", transpose[i][j]);
        }
        printf("\n");
    }

    // Multiply the matrix by itself
    int product[2][2] = {{matrix[0][0] * matrix[0][0] + matrix[0][1] * matrix[1][0], matrix[0][0] * matrix[0][1] + matrix[0][1] * matrix[1][1]}, {matrix[1][0] * matrix[0][0] + matrix[1][1] * matrix[1][0], matrix[1][0] * matrix[0][1] + matrix[1][1] * matrix[1][1]}};

    // Print the product matrix
    printf("Product matrix:\n");
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf("%d ", product[i][j]);
        }
        printf("\n");
    }

    // Free the memory allocated for the transposed matrix
    free(transpose);

    return 0;
}