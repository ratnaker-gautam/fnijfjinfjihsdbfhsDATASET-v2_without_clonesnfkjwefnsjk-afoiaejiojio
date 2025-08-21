//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3

void matrixPrint(int matrix[ROWS][COLS]) {
    int i, j;

    printf("Matrix A:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void matrixAdd(int a[ROWS][COLS], int b[ROWS][COLS], int result[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

void matrixMultiply(int a[ROWS][COLS], int b[COLS][ROWS], int result[ROWS][COLS]) {
    int i, j, k;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            result[i][j] = 0;
            for (k = 0; k < ROWS; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int matrixA[ROWS][COLS], matrixB[ROWS][COLS], result[ROWS][COLS];

    printf("Initial matrices:\n");
    matrixPrint(matrixA);

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrixA[i][j] = rand() % 10 + 1;
            matrixB[i][j] = rand() % 10 + 1;
        }
    }

    printf("\nMatrices after initialization:\n");
    matrixPrint(matrixA);
    matrixPrint(matrixB);

    matrixAdd(matrixA, matrixB, result);

    printf("\nSum of matrices:\n");
    matrixPrint(result);

    printf("\nMatrices before multiplication:\n");
    matrixPrint(matrixA);
    matrixPrint(matrixB);

    matrixMultiply(matrixA, matrixB, result);

    printf("\nProduct of matrices:\n");
    matrixPrint(result);

    return 0;
}