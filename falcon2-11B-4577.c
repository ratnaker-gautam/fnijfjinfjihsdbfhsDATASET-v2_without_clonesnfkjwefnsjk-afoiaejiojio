//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

// Function to print matrix
void print_matrix(int matrix[][3], int row, int col)
{
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
void add_matrix(int matrix1[][3], int matrix2[][3], int result[][3], int row, int col)
{
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

// Function to multiply two matrices
void multiply_matrix(int matrix1[][3], int matrix2[][3], int result[][3], int row1, int col1, int row2, int col2)
{
    int i, j, k;
    for (i = 0; i < row1; i++) {
        for (j = 0; j < col2; j++) {
            result[i][j] = 0;
            for (k = 0; k < col1; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

int main()
{
    int matrix1[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int matrix2[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int result[3][3];

    // Print matrix 1
    printf("Matrix 1:\n");
    print_matrix(matrix1, 3, 3);

    // Add matrix 1 and matrix 2
    printf("Addition of matrix 1 and matrix 2:\n");
    add_matrix(matrix1, matrix2, result, 3, 3);
    print_matrix(result, 3, 3);

    // Multiply matrix 1 and matrix 2
    printf("Multiplication of matrix 1 and matrix 2:\n");
    multiply_matrix(matrix1, matrix2, result, 3, 3, 3, 3);
    print_matrix(result, 3, 3);

    return 0;
}