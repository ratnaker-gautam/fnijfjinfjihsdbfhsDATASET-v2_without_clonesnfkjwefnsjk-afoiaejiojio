//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct {
    int rows;
    int columns;
    int data[MAX_SIZE][MAX_SIZE];
} Matrix;

void printMatrix(Matrix *m) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->columns; j++) {
            printf("%d ", m->data[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(Matrix *m1, Matrix *m2, Matrix *result) {
    if (m1->rows != m2->rows || m1->columns != m2->columns) {
        printf("Error: Matrices dimensions must match for addition.\n");
        return;
    }

    result->rows = m1->rows;
    result->columns = m1->columns;

    for (int i = 0; i < m1->rows; i++) {
        for (int j = 0; j < m1->columns; j++) {
            result->data[i][j] = m1->data[i][j] + m2->data[i][j];
        }
    }
}

void multiplyMatrices(Matrix *m1, Matrix *m2, Matrix *result) {
    if (m1->columns != m2->rows) {
        printf("Error: Matrices dimensions do not allow multiplication.\n");
        return;
    }

    result->rows = m1->rows;
    result->columns = m2->columns;

    for (int i = 0; i < m1->rows; i++) {
        for (int j = 0; j < m2->columns; j++) {
            result->data[i][j] = 0; // Initialize to zero
            for (int k = 0; k < m1->columns; k++) {
                result->data[i][j] += m1->data[i][k] * m2->data[k][j];
            }
        }
    }
}

void transposeMatrix(Matrix *m, Matrix *result) {
    result->rows = m->columns;
    result->columns = m->rows;

    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->columns; j++) {
            result->data[j][i] = m->data[i][j];
        }
    }
}

int main() {
    Matrix m1 = {2, 3, {{1, 2, 3}, {4, 5, 6}}};
    Matrix m2 = {2, 3, {{7, 8, 9}, {10, 11, 12}}};
    Matrix sum, product, transposed;

    printf("Matrix m1:\n");
    printMatrix(&m1);
    printf("\nMatrix m2:\n");
    printMatrix(&m2);

    // Addition of matrices
    addMatrices(&m1, &m2, &sum);
    printf("\nSum of m1 and m2:\n");
    printMatrix(&sum);

    // Multiplication of matrices
    Matrix m3 = {3, 2, {{1, 2}, {3, 4}, {5, 6}}}; // compatible for multiplication
    multiplyMatrices(&m1, &m3, &product);
    printf("\nProduct of m1 and m3:\n");
    printMatrix(&product);

    // Transpose of a matrix
    transposeMatrix(&m1, &transposed);
    printf("\nTranspose of m1:\n");
    printMatrix(&transposed);

    return 0;
}