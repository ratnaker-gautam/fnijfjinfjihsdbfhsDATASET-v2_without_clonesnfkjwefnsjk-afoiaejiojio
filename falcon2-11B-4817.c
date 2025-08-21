//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to print matrix
void printMatrix(int mat[][3], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

// Function to transpose matrix
void transposeMatrix(int mat[][3], int rows, int cols) {
    int tmat[3][3];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            tmat[j][i] = mat[i][j];
        }
    }
    printMatrix(tmat, rows, cols);
}

// Function to multiply matrix
int multiplyMatrix(int mat1[][3], int mat2[][3], int rows1, int cols1, int rows2, int cols2) {
    int result[rows1][cols2];
    for (int i = 0; i < rows1; i++) {
        for (int j = 0; j < cols2; j++) {
            int sum = 0;
            for (int k = 0; k < cols1; k++) {
                sum += mat1[i][k] * mat2[k][j];
            }
            result[i][j] = sum;
        }
    }
    return 0;
}

int main() {
    int mat1[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int mat2[3][3] = {{2, 3, 4}, {5, 6, 7}, {8, 9, 10}};
    int rows1 = 3;
    int cols1 = 3;
    int rows2 = 3;
    int cols2 = 3;

    printMatrix(mat1, rows1, cols1);
    printf("\nTranspose of mat1:\n");
    transposeMatrix(mat1, rows1, cols1);
    printf("\nMultiplication of mat1 and mat2:\n");
    int result = multiplyMatrix(mat1, mat2, rows1, cols1, rows2, cols2);
    printf("Result: %d\n", result);

    return 0;
}