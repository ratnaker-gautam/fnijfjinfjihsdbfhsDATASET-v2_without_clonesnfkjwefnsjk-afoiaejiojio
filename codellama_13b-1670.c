//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: futuristic
/*
 * A futuristic matrix operations example program in C
 */

#include <stdio.h>
#include <stdlib.h>

#define MATRIX_SIZE 10

typedef struct {
    int rows;
    int cols;
    int data[MATRIX_SIZE][MATRIX_SIZE];
} Matrix;

void print_matrix(Matrix matrix) {
    for (int i = 0; i < matrix.rows; i++) {
        for (int j = 0; j < matrix.cols; j++) {
            printf("%d ", matrix.data[i][j]);
        }
        printf("\n");
    }
}

Matrix create_matrix(int rows, int cols) {
    Matrix matrix;
    matrix.rows = rows;
    matrix.cols = cols;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix.data[i][j] = rand() % 10;
        }
    }
    return matrix;
}

Matrix add_matrix(Matrix matrix1, Matrix matrix2) {
    Matrix result;
    result.rows = matrix1.rows;
    result.cols = matrix1.cols;
    for (int i = 0; i < matrix1.rows; i++) {
        for (int j = 0; j < matrix1.cols; j++) {
            result.data[i][j] = matrix1.data[i][j] + matrix2.data[i][j];
        }
    }
    return result;
}

Matrix multiply_matrix(Matrix matrix1, Matrix matrix2) {
    Matrix result;
    result.rows = matrix1.rows;
    result.cols = matrix2.cols;
    for (int i = 0; i < matrix1.rows; i++) {
        for (int j = 0; j < matrix2.cols; j++) {
            result.data[i][j] = 0;
            for (int k = 0; k < matrix1.cols; k++) {
                result.data[i][j] += matrix1.data[i][k] * matrix2.data[k][j];
            }
        }
    }
    return result;
}

Matrix transpose_matrix(Matrix matrix) {
    Matrix result;
    result.rows = matrix.cols;
    result.cols = matrix.rows;
    for (int i = 0; i < matrix.rows; i++) {
        for (int j = 0; j < matrix.cols; j++) {
            result.data[j][i] = matrix.data[i][j];
        }
    }
    return result;
}

int main() {
    srand(time(NULL));

    Matrix matrix1 = create_matrix(3, 3);
    Matrix matrix2 = create_matrix(3, 3);
    print_matrix(matrix1);
    print_matrix(matrix2);

    Matrix result = add_matrix(matrix1, matrix2);
    printf("Addition of two matrices:\n");
    print_matrix(result);

    result = multiply_matrix(matrix1, matrix2);
    printf("Multiplication of two matrices:\n");
    print_matrix(result);

    result = transpose_matrix(matrix1);
    printf("Transpose of the first matrix:\n");
    print_matrix(result);

    return 0;
}