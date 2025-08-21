//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define A_SIZE 3
#define B_SIZE 3

typedef struct Matrix {
    int data[A_SIZE][A_SIZE];
} Matrix;

Matrix createMatrix(int rows, int cols, int initValue) {
    Matrix matrix;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            matrix.data[i][j] = initValue;
        }
    }

    return matrix;
}

void printMatrix(const Matrix *matrix) {
    for (int i = 0; i < A_SIZE; ++i) {
        for (int j = 0; j < A_SIZE; ++j) {
            printf("%2d ", matrix->data[i][j]);
        }
        printf("\n");
    }
}

Matrix addMatrices(const Matrix *matrixA, const Matrix *matrixB) {
    Matrix result = createMatrix(A_SIZE, A_SIZE, 0);

    for (int i = 0; i < A_SIZE; ++i) {
        for (int j = 0; j < A_SIZE; ++j) {
            result.data[i][j] = matrixA->data[i][j] + matrixB->data[i][j];
        }
    }

    return result;
}

Matrix multiplyMatrices(const Matrix *matrixA, const Matrix *matrixB) {
    Matrix result = createMatrix(A_SIZE, B_SIZE, 0);

    for (int i = 0; i < A_SIZE; ++i) {
        for (int j = 0; j < B_SIZE; ++j) {
            for (int k = 0; k < A_SIZE; ++k) {
                result.data[i][j] += matrixA->data[i][k] * matrixB->data[k][j];
            }
        }
    }

    return result;
}

int main(void) {
    Matrix matrixA = createMatrix(A_SIZE, A_SIZE, 1);
    Matrix matrixB = createMatrix(A_SIZE, A_SIZE, 2);

    printf("Matrix A:\n");
    printMatrix(&matrixA);

    printf("Matrix B:\n");
    printMatrix(&matrixB);

    Matrix sum = addMatrices(&matrixA, &matrixB);
    printf("Sum of matrices A and B:\n");
    printMatrix(&sum);

    Matrix product = multiplyMatrices(&matrixA, &matrixB);
    printf("Product of matrices A and B:\n");
    printMatrix(&product);

    freeMatrix(&matrixA);
    freeMatrix(&matrixB);
    freeMatrix(&sum);
    freeMatrix(&product);

    return 0;
}

void freeMatrix(Matrix *matrix) {
    free(matrix);
}