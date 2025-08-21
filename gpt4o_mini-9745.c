//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: careful
#include <stdio.h>
#include <stdlib.h>

void inputMatrix(int rows, int cols, int matrix[rows][cols]) {
    printf("Enter the elements of the matrix (%dx%d):\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("Element [%d][%d]: ", i, j);
            scanf("%d", &matrix[i][j]);
        }
    }
}

void printMatrix(int rows, int cols, int matrix[rows][cols]) {
    printf("Matrix (%dx%d):\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int rows, int cols, int matrixA[rows][cols], int matrixB[rows][cols], int result[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = matrixA[i][j] + matrixB[i][j];
        }
    }
}

void subtractMatrices(int rows, int cols, int matrixA[rows][cols], int matrixB[rows][cols], int result[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = matrixA[i][j] - matrixB[i][j];
        }
    }
}

void multiplyMatrices(int rowsA, int colsA, int rowsB, int colsB, int matrixA[rowsA][colsA], int matrixB[rowsB][colsB], int result[rowsA][colsB]) {
    if (colsA != rowsB) {
        printf("Error: Incompatible matrices for multiplication!\n");
        return;
    }

    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            result[i][j] = 0;
            for (int k = 0; k < colsA; k++) {
                result[i][j] += matrixA[i][k] * matrixB[k][j];
            }
        }
    }
}

void transposeMatrix(int rows, int cols, int matrix[rows][cols], int result[cols][rows]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}

int main() {
    int rowsA, colsA, rowsB, colsB;

    printf("Enter dimensions for Matrix A (rows and columns): ");
    scanf("%d %d", &rowsA, &colsA);
    
    int matrixA[rowsA][colsA];
    inputMatrix(rowsA, colsA, matrixA);
    printMatrix(rowsA, colsA, matrixA);
    
    printf("Enter dimensions for Matrix B (rows and columns): ");
    scanf("%d %d", &rowsB, &colsB);

    // Addition and subtraction require matrices of the same dimensions
    if (rowsA != rowsB || colsA != colsB) {
        printf("Matrix A and Matrix B must have the same dimensions for addition and subtraction.\n");
        return 1;
    }

    int matrixB[rowsB][colsB];
    inputMatrix(rowsB, colsB, matrixB);
    printMatrix(rowsB, colsB, matrixB);

    int addResult[rowsA][colsA];
    int subResult[rowsA][colsA];

    addMatrices(rowsA, colsA, matrixA, matrixB, addResult);
    printf("Result of Matrix A + Matrix B:\n");
    printMatrix(rowsA, colsA, addResult);

    subtractMatrices(rowsA, colsA, matrixA, matrixB, subResult);
    printf("Result of Matrix A - Matrix B:\n");
    printMatrix(rowsA, colsA, subResult);

    // Multiplication: The number of columns of A must equal the number of rows of B
    if (colsA != rowsB) {
        printf("Matrix A columns must match Matrix B rows for multiplication.\n");
        return 1;
    }

    int mulResult[rowsA][colsB];
    multiplyMatrices(rowsA, colsA, rowsB, colsB, matrixA, matrixB, mulResult);
    printf("Result of Matrix A * Matrix B:\n");
    printMatrix(rowsA, colsB, mulResult);

    int transposeResult[colsA][rowsA];
    transposeMatrix(rowsA, colsA, matrixA, transposeResult);
    printf("Transpose of Matrix A:\n");
    printMatrix(colsA, rowsA, transposeResult);

    return 0;
}