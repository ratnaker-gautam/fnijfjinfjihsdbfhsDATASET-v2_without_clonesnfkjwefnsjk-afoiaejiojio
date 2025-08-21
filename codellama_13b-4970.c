//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: happy
void main()
{
    int matrix1[2][2] = { {1, 2}, {3, 4} };
    int matrix2[2][2] = { {5, 6}, {7, 8} };
    int result[2][2];

    printf("Matrix 1:\n");
    printMatrix(matrix1);
    printf("\n");

    printf("Matrix 2:\n");
    printMatrix(matrix2);
    printf("\n");

    // Add matrices
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }

    printf("Result of addition:\n");
    printMatrix(result);

    // Subtract matrices
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            result[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }

    printf("Result of subtraction:\n");
    printMatrix(result);

    // Multiply matrices
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            result[i][j] = matrix1[i][j] * matrix2[i][j];
        }
    }

    printf("Result of multiplication:\n");
    printMatrix(result);

    // Transpose matrices
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            result[i][j] = matrix1[j][i];
        }
    }

    printf("Result of transpose:\n");
    printMatrix(result);
}

void printMatrix(int matrix[2][2])
{
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}