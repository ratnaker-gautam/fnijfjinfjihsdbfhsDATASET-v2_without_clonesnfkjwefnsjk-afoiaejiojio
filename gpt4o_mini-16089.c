//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct {
    int data[MAX_SIZE][MAX_SIZE];
    int rows;
    int cols;
} Matrix;

void initializeMatrix(Matrix* mat, int rows, int cols) {
    mat->rows = rows;
    mat->cols = cols;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            mat->data[i][j] = rand() % 10; // Random values between 0-9
        }
    }
}

void printMatrix(const Matrix* mat) {
    for (int i = 0; i < mat->rows; i++) {
        for (int j = 0; j < mat->cols; j++) {
            printf("%d ", mat->data[i][j]);
        }
        printf("\n");
    }
}

Matrix addMatrices(const Matrix* a, const Matrix* b) {
    if (a->rows != b->rows || a->cols != b->cols) {
        fprintf(stderr, "Error: Matrices must have the same dimensions to add.\n");
        exit(EXIT_FAILURE);
    }

    Matrix result;
    result.rows = a->rows;
    result.cols = a->cols;

    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < a->cols; j++) {
            result.data[i][j] = a->data[i][j] + b->data[i][j];
        }
    }
    return result;
}

Matrix multiplyMatrices(const Matrix* a, const Matrix* b) {
    if (a->cols != b->rows) {
        fprintf(stderr, "Error: Number of columns of A must equal number of rows of B.\n");
        exit(EXIT_FAILURE);
    }

    Matrix result;
    result.rows = a->rows;
    result.cols = b->cols;

    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < b->cols; j++) {
            result.data[i][j] = 0; // Initialize
            for (int k = 0; k < a->cols; k++) {
                result.data[i][j] += a->data[i][k] * b->data[k][j];
            }
        }
    }
    return result;
}

void transposeMatrix(const Matrix* mat, Matrix* result) {
    result->rows = mat->cols;
    result->cols = mat->rows;

    for (int i = 0; i < mat->rows; i++) {
        for (int j = 0; j < mat->cols; j++) {
            result->data[j][i] = mat->data[i][j];
        }
    }
}

int main() {
    Matrix mat1, mat2;

    initializeMatrix(&mat1, 3, 3);
    initializeMatrix(&mat2, 3, 3);

    printf("Matrix 1:\n");
    printMatrix(&mat1);
    
    printf("\nMatrix 2:\n");
    printMatrix(&mat2);

    // Adding matrices
    printf("\nAdding Matrix 1 and Matrix 2:\n");
    Matrix sum = addMatrices(&mat1, &mat2);
    printMatrix(&sum);

    // Multiplying matrices
    printf("\nMultiplying Matrix 1 and Matrix 2:\n");
    Matrix product = multiplyMatrices(&mat1, &mat2);
    printMatrix(&product);

    // Transposing matrix 1
    printf("\nTransposing Matrix 1:\n");
    Matrix transposed;
    transposeMatrix(&mat1, &transposed);
    printMatrix(&transposed);

    return 0;
}