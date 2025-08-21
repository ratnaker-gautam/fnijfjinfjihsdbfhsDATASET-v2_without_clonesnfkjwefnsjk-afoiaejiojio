//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

// Function to print a matrix
void printMatrix(int matrix[][4], int rows, int cols)
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to multiply two matrices
int **multiplyMatrices(int matrix1[][4], int matrix2[][4], int rows1, int cols1, int rows2, int cols2)
{
    int **result = NULL;
    if (rows1!= cols2) {
        printf("Matrices cannot be multiplied\n");
        return NULL;
    }

    result = (int **)malloc(rows1 * sizeof(int *));
    for (int i = 0; i < rows1; i++) {
        result[i] = (int *)malloc(cols2 * sizeof(int));
        for (int j = 0; j < cols2; j++) {
            int sum = 0;
            for (int k = 0; k < cols1; k++) {
                sum += matrix1[i][k] * matrix2[k][j];
            }
            result[i][j] = sum;
        }
    }
    return result;
}

int main()
{
    int matrix1[][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    int matrix2[][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    int rows1 = sizeof(matrix1) / sizeof(matrix1[0]);
    int cols1 = sizeof(matrix1[0]) / sizeof(matrix1[0][0]);
    int rows2 = sizeof(matrix2) / sizeof(matrix2[0]);
    int cols2 = sizeof(matrix2[0]) / sizeof(matrix2[0][0]);

    int **result = multiplyMatrices(matrix1, matrix2, rows1, cols1, rows2, cols2);

    if (result!= NULL) {
        printMatrix(result, rows1, cols2);
        free(result);
    }

    return 0;
}