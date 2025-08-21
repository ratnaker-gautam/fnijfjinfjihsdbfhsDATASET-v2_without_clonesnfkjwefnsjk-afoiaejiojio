//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define ROWS 4
#define COLS 4

/* Function to print a matrix */
void printMatrix(int matrix[][COLS], int rows, int cols) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

/* Function to add two matrices */
int addMatrix(int matrix1[][COLS], int matrix2[][COLS], int matrix3[][COLS], int rows, int cols) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            matrix3[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
    return 0;
}

/* Function to multiply two matrices */
int multiplyMatrix(int matrix1[][COLS], int matrix2[][COLS], int matrix3[][COLS], int rows, int cols) {
    int i, j, k;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            matrix3[i][j] = 0;
            for (k = 0; k < cols; k++) {
                matrix3[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
    return 0;
}

int main() {
    int matrix1[ROWS][COLS], matrix2[ROWS][COLS], matrix3[ROWS][COLS];

    /* Generate random matrices */
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix1[i][j] = rand() % 10;
            matrix2[i][j] = rand() % 10;
        }
    }

    /* Print matrix 1 */
    printMatrix(matrix1, ROWS, COLS);
    printf("\n");

    /* Print matrix 2 */
    printMatrix(matrix2, ROWS, COLS);
    printf("\n");

    /* Add matrix 1 and 2 */
    addMatrix(matrix1, matrix2, matrix3, ROWS, COLS);

    /* Print the result */
    printMatrix(matrix3, ROWS, COLS);
    printf("\n");

    /* Multiply matrix 1 and 2 */
    multiplyMatrix(matrix1, matrix2, matrix3, ROWS, COLS);

    /* Print the result */
    printMatrix(matrix3, ROWS, COLS);
    printf("\n");

    return 0;
}