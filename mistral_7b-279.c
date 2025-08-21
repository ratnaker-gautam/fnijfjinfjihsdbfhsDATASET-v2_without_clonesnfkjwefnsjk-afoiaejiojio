//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define SIZE 5

typedef struct {
    float data[SIZE][SIZE];
} Matrix;

Matrix createMatrix() {
    Matrix mat;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            mat.data[i][j] = rand() / (RAND_MAX / 10.0 + 1.0);
        }
    }
    return mat;
}

void printMatrix(Matrix mat) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%.2f ", mat.data[i][j]);
        }
        printf("\n");
    }
}

Matrix addMatrices(Matrix mat1, Matrix mat2) {
    Matrix result;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            result.data[i][j] = mat1.data[i][j] + mat2.data[i][j];
        }
    }
    return result;
}

Matrix multiplyMatrices(Matrix mat1, Matrix mat2) {
    Matrix result;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            result.data[i][j] = 0;
            for (int k = 0; k < SIZE; k++) {
                result.data[i][j] += mat1.data[i][k] * mat2.data[k][j];
            }
        }
    }

    return result;
}

int main() {
    srand(time(NULL));

    Matrix mat1 = createMatrix();
    Matrix mat2 = createMatrix();

    printf("Matrix 1:\n");
    printMatrix(mat1);

    printf("Matrix 2:\n");
    printMatrix(mat2);

    Matrix sum = addMatrices(mat1, mat2);
    printf("Sum of Matrices:\n");
    printMatrix(sum);

    Matrix product = multiplyMatrices(mat1, mat2);
    printf("Product of Matrices:\n");
    printMatrix(product);

    return 0;
}