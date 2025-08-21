//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define ROWS 3
#define COLS 3

typedef struct {
    double data[ROWS][COLS];
} Matrix;

Matrix createMatrix() {
    Matrix mat;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            mat.data[i][j] = rand() / (double)RAND_MAX;
        }
    }
    return mat;
}

void printMatrix(Matrix mat) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%.2f ", mat.data[i][j]);
        }
        printf("\n");
    }
}

Matrix addMatrices(Matrix mat1, Matrix mat2) {
    Matrix result;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            result.data[i][j] = mat1.data[i][j] + mat2.data[i][j];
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

    printf("\nSum of Matrices:\n");
    printMatrix(sum);

    return 0;
}