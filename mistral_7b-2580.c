//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    float m[3][3];
} Matrix;

Matrix createMatrix(float values[9]) {
    Matrix matrix;
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            matrix.m[i][j] = values[i * 3 + j];
        }
    }

    return matrix;
}

void printMatrix(const Matrix matrix) {
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%.2f ", matrix.m[i][j]);
        }
        printf("\n");
    }
}

Matrix addMatrices(const Matrix a, const Matrix b) {
    Matrix result;
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            result.m[i][j] = a.m[i][j] + b.m[i][j];
        }
    }

    return result;
}

Matrix multiplyMatrices(const Matrix a, const Matrix b) {
    Matrix result;
    int i, j, k;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            result.m[i][j] = 0.0;
            for (k = 0; k < 3; k++) {
                result.m[i][j] += a.m[i][k] * b.m[k][j];
            }
        }
    }

    return result;
}

int main() {
    float matrix1Values[9] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
    float matrix2Values[9] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};

    Matrix matrix1 = createMatrix(matrix1Values);
    Matrix matrix2 = createMatrix(matrix2Values);

    printf("Matrix 1:\n");
    printMatrix(matrix1);

    printf("Matrix 2:\n");
    printMatrix(matrix2);

    printf("Sum:\n");
    Matrix sum = addMatrices(matrix1, matrix2);
    printMatrix(sum);

    printf("Product:\n");
    Matrix product = multiplyMatrices(matrix1, matrix2);
    printMatrix(product);

    return 0;
}