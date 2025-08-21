//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 10

void print_matrix(int matrix[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void matrix_add(int matrix1[N][N], int matrix2[N][N], int result[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void matrix_multiply(int matrix1[N][N], int matrix2[N][N], int result[N][N]) {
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
    int matrix1[N][N], matrix2[N][N], result[N][N];

    // Initialize matrix1 and matrix2
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matrix1[i][j] = rand() % 10;
            matrix2[i][j] = rand() % 10;
        }
    }

    // Print matrix1 and matrix2
    printf("Matrix1:\n");
    print_matrix(matrix1);
    printf("Matrix2:\n");
    print_matrix(matrix2);

    // Add matrix1 and matrix2
    printf("Matrix Addition:\n");
    matrix_add(matrix1, matrix2, result);
    print_matrix(result);

    // Multiply matrix1 and matrix2
    printf("Matrix Multiplication:\n");
    matrix_multiply(matrix1, matrix2, result);
    print_matrix(result);

    return 0;
}