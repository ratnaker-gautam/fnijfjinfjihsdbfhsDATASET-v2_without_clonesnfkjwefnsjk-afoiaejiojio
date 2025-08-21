//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define N 3

// Function to print a matrix
void printMatrix(int matrix[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
void addMatrices(int matrix1[N][N], int matrix2[N][N], int result[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

// Function to multiply two matrices
void multiplyMatrices(int matrix1[N][N], int matrix2[N][N], int result[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = 0;
            for (int k = 0; k < N; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

int main() {
    // Initialize matrices
    int matrix1[N][N] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int matrix2[N][N] = {{10, 11, 12}, {13, 14, 15}, {16, 17, 18}};
    int result[N][N] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};

    // Add matrices
    addMatrices(matrix1, matrix2, result);
    printf("Matrix 1 + Matrix 2:\n");
    printMatrix(result);

    // Multiply matrices
    multiplyMatrices(matrix1, matrix2, result);
    printf("Matrix 1 x Matrix 2:\n");
    printMatrix(result);

    return 0;
}