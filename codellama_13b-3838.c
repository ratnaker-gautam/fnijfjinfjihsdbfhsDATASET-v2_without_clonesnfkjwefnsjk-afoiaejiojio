//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: random
// Unique C Matrix Operations Example Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_SIZE 10

void init_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]);
void print_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]);
void transpose_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE], int transposed_matrix[MATRIX_SIZE][MATRIX_SIZE]);
void multiply_matrix(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result_matrix[MATRIX_SIZE][MATRIX_SIZE]);

int main() {
    int matrix1[MATRIX_SIZE][MATRIX_SIZE];
    int matrix2[MATRIX_SIZE][MATRIX_SIZE];
    int result_matrix[MATRIX_SIZE][MATRIX_SIZE];

    init_matrix(matrix1);
    init_matrix(matrix2);

    printf("Matrix 1:\n");
    print_matrix(matrix1);

    printf("Matrix 2:\n");
    print_matrix(matrix2);

    transpose_matrix(matrix1, result_matrix);
    printf("Transposed Matrix 1:\n");
    print_matrix(result_matrix);

    multiply_matrix(matrix1, matrix2, result_matrix);
    printf("Matrix Multiplication Result:\n");
    print_matrix(result_matrix);

    return 0;
}

void init_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    int i, j;
    for (i = 0; i < MATRIX_SIZE; i++) {
        for (j = 0; j < MATRIX_SIZE; j++) {
            matrix[i][j] = rand() % 10;
        }
    }
}

void print_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    int i, j;
    for (i = 0; i < MATRIX_SIZE; i++) {
        for (j = 0; j < MATRIX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void transpose_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE], int transposed_matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    int i, j;
    for (i = 0; i < MATRIX_SIZE; i++) {
        for (j = 0; j < MATRIX_SIZE; j++) {
            transposed_matrix[i][j] = matrix[j][i];
        }
    }
}

void multiply_matrix(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result_matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    int i, j, k;
    for (i = 0; i < MATRIX_SIZE; i++) {
        for (j = 0; j < MATRIX_SIZE; j++) {
            result_matrix[i][j] = 0;
            for (k = 0; k < MATRIX_SIZE; k++) {
                result_matrix[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}