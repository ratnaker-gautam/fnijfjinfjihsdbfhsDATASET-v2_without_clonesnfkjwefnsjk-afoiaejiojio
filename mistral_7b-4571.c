//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: retro
#include <stdio.h>

// Define matrix size
#define ROWS 3
#define COLS 3

// Define matrix A
int matrixA[ROWS][COLS] = { {1, 2, 3}, {4, 5, 6}, {7, 8, 9} };

// Define matrix B
int matrixB[ROWS][COLS] = { {9, 8, 7}, {6, 5, 4}, {3, 2, 1} };

// Function to add two matrices
void addMatrices(int result[ROWS][COLS], int a[ROWS][COLS], int b[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

// Function to subtract one matrix from another
void subtractMatrices(int result[ROWS][COLS], int a[ROWS][COLS], int b[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            result[i][j] = a[i][j] - b[i][j];
        }
    }
}

// Function to multiply two matrices
void multiplyMatrices(int result[ROWS][COLS], int a[ROWS][COLS], int b[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            result[i][j] = 0;
            for (int k = 0; k < COLS; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

// Function to find the transpose of a matrix
void transposeMatrix(int result[COLS][ROWS], int a[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            result[j][i] = a[i][j];
        }
    }
}

// Function to print a matrix
void printMatrix(int matrix[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Result matrices for addition, subtraction, and multiplication
    int resultAdd[ROWS][COLS], resultSubtract[ROWS][COLS], resultMultiply[ROWS][COLS];

    // Perform matrix addition
    addMatrices(resultAdd, matrixA, matrixB);
    printf("Matrix A + Matrix B:\n");
    printMatrix(resultAdd);

    // Perform matrix subtraction
    subtractMatrices(resultSubtract, matrixA, matrixB);
    printf("Matrix A - Matrix B:\n");
    printMatrix(resultSubtract);

    // Perform matrix multiplication
    multiplyMatrices(resultMultiply, matrixA, matrixB);
    printf("Matrix A * Matrix B:\n");
    printMatrix(resultMultiply);

    // Perform matrix transpose
    int transposeResult[COLS][ROWS];
    transposeMatrix(transposeResult, matrixA);
    printf("Transpose of Matrix A:\n");
    printMatrix(transposeResult);

    return 0;
}