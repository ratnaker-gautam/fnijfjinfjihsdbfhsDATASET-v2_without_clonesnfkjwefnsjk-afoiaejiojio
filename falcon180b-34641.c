//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

// function prototypes
void createMatrix(int matrix[MAX][MAX]);
void printMatrix(int matrix[MAX][MAX]);
void transposeMatrix(int matrix[MAX][MAX]);
void multiplyMatrices(int matrix1[MAX][MAX], int matrix2[MAX][MAX], int result[MAX][MAX]);

int main() {
    int matrix1[MAX][MAX], matrix2[MAX][MAX], result[MAX][MAX];

    // create two matrices
    createMatrix(matrix1);
    createMatrix(matrix2);

    // print the matrices
    printf("Matrix 1:\n");
    printMatrix(matrix1);
    printf("Matrix 2:\n");
    printMatrix(matrix2);

    // transpose matrix 1
    transposeMatrix(matrix1);
    printf("Transposed Matrix 1:\n");
    printMatrix(matrix1);

    // multiply matrices
    multiplyMatrices(matrix1, matrix2, result);
    printf("Result:\n");
    printMatrix(result);

    return 0;
}

// function to create a matrix with random values
void createMatrix(int matrix[MAX][MAX]) {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

// function to print a matrix
void printMatrix(int matrix[MAX][MAX]) {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// function to transpose a matrix
void transposeMatrix(int matrix[MAX][MAX]) {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            int temp = matrix[i][j];
            matrix[i][j] = matrix[j][i];
            matrix[j][i] = temp;
        }
    }
}

// function to multiply two matrices
void multiplyMatrices(int matrix1[MAX][MAX], int matrix2[MAX][MAX], int result[MAX][MAX]) {
    int i, j, k;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            result[i][j] = 0;
            for (k = 0; k < MAX; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}