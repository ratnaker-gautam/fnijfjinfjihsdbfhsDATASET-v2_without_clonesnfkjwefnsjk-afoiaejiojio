//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int rows, cols;
    int **data;
} Matrix;

void createMatrix(Matrix *mat, int rows, int cols) {
    mat->rows = rows;
    mat->cols = cols;
    mat->data = malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        mat->data[i] = calloc(cols, sizeof(int));
    }
}

void printMatrix(Matrix mat) {
    for (int i = 0; i < mat.rows; i++) {
        for (int j = 0; j < mat.cols; j++) {
            printf("%3d ", mat.data[i][j]);
        }
        printf("\n");
    }
}

void multiplyMatrices(Matrix a, Matrix b, Matrix *result) {
    result->rows = a.rows;
    result->cols = b.cols;

    result->data = malloc(result->rows * sizeof(int *));
    for (int i = 0; i < result->rows; i++) {
        result->data[i] = calloc(result->cols, sizeof(int));
    }

    for (int i = 0; i < result->rows; i++) {
        for (int j = 0; j < result->cols; j++) {
            for (int k = 0; k < a.cols; k++) {
                result->data[i][j] += a.data[i][k] * b.data[k][j];
            }
        }
    }
}

int main() {
    Matrix a, b, result;

    // Create first matrix
    createMatrix(&a, 2, 3);
    a.data[0][0] = 1; a.data[0][1] = 2; a.data[0][2] = 3;
    a.data[1][0] = 4; a.data[1][1] = 5; a.data[1][2] = 6;

    // Create second matrix
    createMatrix(&b, 3, 1);
    b.data[0][0] = 7;
    b.data[1][0] = 8;
    b.data[2][0] = 9;

    // Multiply matrices
    multiplyMatrices(a, b, &result);

    // Print results
    printf("First matrix:\n");
    printMatrix(a);
    printf("\nSecond matrix:\n");
    printMatrix(b);
    printf("\nResult of multiplication:\n");
    printMatrix(result);

    // Free memory
    for (int i = 0; i < a.rows; i++) {
        free(a.data[i]);
    }
    free(a.data);

    for (int i = 0; i < b.rows; i++) {
        free(b.data[i]);
    }
    free(b.data);

    for (int i = 0; i < result.rows; i++) {
        free(result.data[i]);
    }
    free(result.data);

    return 0;
}