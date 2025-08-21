//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void create_matrix(int matrix[ROWS][COLS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

void print_matrix(int matrix[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void transpose_matrix(int matrix[ROWS][COLS]) {
    int i, j;
    int new_matrix[COLS][ROWS];
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            new_matrix[j][i] = matrix[i][j];
        }
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            matrix[i][j] = new_matrix[j][i];
        }
    }
}

void multiply_matrices(int matrix1[ROWS][COLS], int matrix2[ROWS][COLS]) {
    int i, j, k;
    int result_matrix[ROWS][COLS];
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            result_matrix[i][j] = 0;
            for (k = 0; k < ROWS; k++) {
                result_matrix[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            matrix1[i][j] = result_matrix[i][j];
        }
    }
}

int main() {
    int matrix1[ROWS][COLS], matrix2[ROWS][COLS];
    create_matrix(matrix1);
    create_matrix(matrix2);
    printf("Matrix 1:\n");
    print_matrix(matrix1);
    printf("Matrix 2:\n");
    print_matrix(matrix2);
    transpose_matrix(matrix1);
    printf("Transpose of Matrix 1:\n");
    print_matrix(matrix1);
    multiply_matrices(matrix1, matrix2);
    printf("Product of Matrix 1 and Matrix 2:\n");
    print_matrix(matrix1);
    return 0;
}