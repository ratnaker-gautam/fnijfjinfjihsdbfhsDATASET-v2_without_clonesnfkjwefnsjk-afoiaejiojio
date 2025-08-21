//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#define DIM 5

typedef struct {
    double data[DIM][DIM];
    int rows, cols;
} Matrix;

Matrix createMatrix(int rows, int cols) {
    Matrix mat;
    mat.rows = rows;
    mat.cols = cols;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            mat.data[i][j] = 0;
        }
    }
    return mat;
}

void printMatrix(Matrix mat) {
    for (int i = 0; i < mat.rows; i++) {
        for (int j = 0; j < mat.cols; j++) {
            printf("%.2f ", mat.data[i][j]);
        }
        printf("\n");
    }
}

Matrix addMatrices(Matrix mat1, Matrix mat2) {
    if (mat1.rows != mat2.rows || mat1.cols != mat2.cols) {
        fprintf(stderr, "Error: Matrices have different dimensions!\n");
        exit(EXIT_FAILURE);
    }

    Matrix result;
    result = createMatrix(mat1.rows, mat1.cols);

    for (int i = 0; i < mat1.rows; i++) {
        for (int j = 0; j < mat1.cols; j++) {
            result.data[i][j] = mat1.data[i][j] + mat2.data[i][j];
        }
    }

    return result;
}

Matrix multiplyMatrices(Matrix mat1, Matrix mat2) {
    if (mat1.cols != mat2.rows) {
        fprintf(stderr, "Error: Matrices have incompatible dimensions!\n");
        exit(EXIT_FAILURE);
    }

    Matrix result;
    result = createMatrix(mat1.rows, mat2.cols);

    for (int i = 0; i < mat1.rows; i++) {
        for (int j = 0; j < mat2.cols; j++) {
            for (int k = 0; k < mat1.cols; k++) {
                result.data[i][j] += mat1.data[i][k] * mat2.data[k][j];
            }
        }
    }

    return result;
}

int main() {
    Matrix A = createMatrix(DIM, DIM);
    Matrix B = createMatrix(DIM, DIM);
    Matrix C;

    printf("Enter elements of matrix A:\n");
    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            scanf("%lf", &A.data[i][j]);
        }
    }

    printf("Enter elements of matrix B:\n");
    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            scanf("%lf", &B.data[i][j]);
        }
    }

    C = addMatrices(multiplyMatrices(A, B), A);

    printf("Matrix A:\n");
    printMatrix(A);

    printf("Matrix B:\n");
    printMatrix(B);

    printf("Result of multiplication (A * B):\n");
    printMatrix(multiplyMatrices(A, B));

    printf("Result of addition (C = A + (A * B)):");
    printMatrix(C);

    return 0;
}