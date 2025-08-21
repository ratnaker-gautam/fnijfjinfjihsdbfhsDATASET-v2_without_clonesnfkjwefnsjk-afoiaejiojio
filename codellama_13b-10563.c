//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: careful
// Example program to perform matrix operations in C
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define M 3
#define N 3

// Function to print a matrix
void printMatrix(int matrix[M][N]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
void addMatrix(int matrix1[M][N], int matrix2[M][N], int result[M][N]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

// Function to multiply two matrices
void multiplyMatrix(int matrix1[M][N], int matrix2[M][N], int result[M][N]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = 0;
            for (int k = 0; k < N; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

// Function to transpose a matrix
void transposeMatrix(int matrix[M][N], int result[M][N]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = matrix[j][i];
        }
    }
}

int main() {
    // Initialize matrices
    int matrix1[M][N] = { {1, 2, 3}, {4, 5, 6}, {7, 8, 9} };
    int matrix2[M][N] = { {1, 2, 3}, {4, 5, 6}, {7, 8, 9} };
    int result[M][N] = { {0, 0, 0}, {0, 0, 0}, {0, 0, 0} };

    // Add two matrices
    addMatrix(matrix1, matrix2, result);
    printf("Addition of two matrices:\n");
    printMatrix(result);

    // Multiply two matrices
    multiplyMatrix(matrix1, matrix2, result);
    printf("Multiplication of two matrices:\n");
    printMatrix(result);

    // Transpose a matrix
    transposeMatrix(matrix1, result);
    printf("Transpose of matrix1:\n");
    printMatrix(result);

    return 0;
}