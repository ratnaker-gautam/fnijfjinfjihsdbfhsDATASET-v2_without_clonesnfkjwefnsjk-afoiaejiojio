//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10

// Function to initialize matrix with random values
void init_matrix(int matrix[MAX_ROWS][MAX_COLS]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

// Function to print matrix
void print_matrix(int matrix[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to transpose matrix
void transpose_matrix(int matrix[MAX_ROWS][MAX_COLS], int transpose[MAX_COLS][MAX_ROWS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            transpose[j][i] = matrix[i][j];
        }
    }
}

// Function to add matrices
void add_matrices(int matrix1[MAX_ROWS][MAX_COLS], int matrix2[MAX_ROWS][MAX_COLS], int result[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

// Function to multiply matrices
void multiply_matrices(int matrix1[MAX_ROWS][MAX_COLS], int matrix2[MAX_ROWS][MAX_COLS], int result[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            result[i][j] = 0;
            for (int k = 0; k < MAX_COLS; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

int main() {
    int matrix1[MAX_ROWS][MAX_COLS], matrix2[MAX_ROWS][MAX_COLS], transpose[MAX_COLS][MAX_ROWS], result[MAX_ROWS][MAX_COLS];

    // Initialize matrices with random values
    init_matrix(matrix1);
    init_matrix(matrix2);

    // Print original matrices
    printf("Matrix 1:\n");
    print_matrix(matrix1);
    printf("\nMatrix 2:\n");
    print_matrix(matrix2);

    // Transpose matrix 1
    transpose_matrix(matrix1, transpose);
    printf("\nTranspose of Matrix 1:\n");
    print_matrix(transpose);

    // Add matrices
    add_matrices(matrix1, matrix2, result);
    printf("\nSum of Matrices:\n");
    print_matrix(result);

    // Multiply matrices
    multiply_matrices(matrix1, matrix2, result);
    printf("\nProduct of Matrices:\n");
    print_matrix(result);

    return 0;
}