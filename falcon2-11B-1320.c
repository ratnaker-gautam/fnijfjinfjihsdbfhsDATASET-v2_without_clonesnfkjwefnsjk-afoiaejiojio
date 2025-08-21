//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define ROWS 2
#define COLS 2

void printMatrix(int matrix[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void matrixAddition(int matrix1[][COLS], int matrix2[][COLS], int matrix3[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix3[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void matrixSubtraction(int matrix1[][COLS], int matrix2[][COLS], int matrix3[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix3[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }
}

void matrixMultiplication(int matrix1[][COLS], int matrix2[][COLS], int matrix3[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix3[i][j] = 0;
            for (int k = 0; k < COLS; k++) {
                matrix3[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

int main() {
    int matrix1[ROWS][COLS] = { {1, 2}, {3, 4} };
    int matrix2[ROWS][COLS] = { {5, 6}, {7, 8} };
    int matrix3[ROWS][COLS] = { {0, 0} };

    printMatrix(matrix1);
    printf("\n");
    printMatrix(matrix2);
    printf("\n");

    matrixAddition(matrix1, matrix2, matrix3);
    printMatrix(matrix3);
    printf("\n");

    matrixSubtraction(matrix1, matrix2, matrix3);
    printMatrix(matrix3);
    printf("\n");

    matrixMultiplication(matrix1, matrix2, matrix3);
    printMatrix(matrix3);
    printf("\n");

    return 0;
}