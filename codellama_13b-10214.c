//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: creative
// Matrix Operations Example Program

#include <stdio.h>
#include <stdlib.h>

#define N 4

// Function to print a matrix
void print_matrix(int matrix[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
void add_matrices(int matrix1[N][N], int matrix2[N][N], int result[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

// Function to multiply two matrices
void multiply_matrices(int matrix1[N][N], int matrix2[N][N], int result[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = 0;
            for (int k = 0; k < N; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

// Function to transpose a matrix
void transpose_matrix(int matrix[N][N], int result[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}

int main() {
    // Initialize two matrices
    int matrix1[N][N] = { {1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16} };
    int matrix2[N][N] = { {16, 15, 14, 13}, {12, 11, 10, 9}, {8, 7, 6, 5}, {4, 3, 2, 1} };

    // Print the matrices
    printf("Matrix 1:\n");
    print_matrix(matrix1);
    printf("Matrix 2:\n");
    print_matrix(matrix2);

    // Add the matrices
    int result1[N][N];
    add_matrices(matrix1, matrix2, result1);
    printf("Matrix 1 + Matrix 2:\n");
    print_matrix(result1);

    // Multiply the matrices
    int result2[N][N];
    multiply_matrices(matrix1, matrix2, result2);
    printf("Matrix 1 * Matrix 2:\n");
    print_matrix(result2);

    // Transpose the matrices
    int result3[N][N];
    transpose_matrix(matrix1, result3);
    printf("Transpose of Matrix 1:\n");
    print_matrix(result3);

    return 0;
}