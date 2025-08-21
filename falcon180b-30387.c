//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define ROWS 3
#define COLS 3

// function to print a matrix
void print_matrix(int matrix[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// function to add two matrices
void add_matrices(int matrix1[ROWS][COLS], int matrix2[ROWS][COLS], int result[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

// function to multiply two matrices
void multiply_matrices(int matrix1[ROWS][COLS], int matrix2[ROWS][COLS], int result[ROWS][COLS]) {
    int i, j, k;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            result[i][j] = 0;
            for (k = 0; k < ROWS; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

// function to transpose a matrix
void transpose_matrix(int matrix[ROWS][COLS], int result[COLS][ROWS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}

int main() {
    int matrix1[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int matrix2[ROWS][COLS] = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};
    int result_add[ROWS][COLS];
    int result_mul[ROWS][COLS];
    int result_transpose[COLS][ROWS];

    // add matrices
    add_matrices(matrix1, matrix2, result_add);
    printf("Result of adding matrices:\n");
    print_matrix(result_add);

    // multiply matrices
    multiply_matrices(matrix1, matrix2, result_mul);
    printf("\nResult of multiplying matrices:\n");
    print_matrix(result_mul);

    // transpose matrix
    transpose_matrix(matrix1, result_transpose);
    printf("\nTransposed matrix:\n");
    print_matrix(result_transpose);

    return 0;
}