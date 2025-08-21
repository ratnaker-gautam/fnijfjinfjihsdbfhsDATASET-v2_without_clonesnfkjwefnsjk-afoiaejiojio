//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

#define MATRIX_SIZE 10

typedef struct {
    int matrix[MATRIX_SIZE][MATRIX_SIZE];
} Matrix;

void print_matrix(Matrix *matrix) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("%d ", matrix->matrix[i][j]);
        }
        printf("\n");
    }
}

void multiply_matrix(Matrix *matrix1, Matrix *matrix2, Matrix *result) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            int sum = 0;
            for (int k = 0; k < MATRIX_SIZE; k++) {
                sum += matrix1->matrix[i][k] * matrix2->matrix[k][j];
            }
            result->matrix[i][j] = sum;
        }
    }
}

void transpose_matrix(Matrix *matrix) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = i + 1; j < MATRIX_SIZE; j++) {
            int temp = matrix->matrix[i][j];
            matrix->matrix[i][j] = matrix->matrix[j][i];
            matrix->matrix[j][i] = temp;
        }
    }
}

int main() {
    Matrix matrix1, matrix2, result;

    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrix1.matrix[i][j] = i + j;
            matrix2.matrix[i][j] = i - j;
        }
    }

    print_matrix(&matrix1);
    print_matrix(&matrix2);

    multiply_matrix(&matrix1, &matrix2, &result);
    print_matrix(&result);

    transpose_matrix(&matrix1);
    print_matrix(&matrix1);

    return 0;
}