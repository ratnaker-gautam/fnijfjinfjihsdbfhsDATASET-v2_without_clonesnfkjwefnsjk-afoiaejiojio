//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

// Function to fill a matrix with random numbers
void fillMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    printf("Filling the matrix with random numbers:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 10; // Fill with numbers from 0 to 9
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to print a matrix
void printMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    printf("\nThe matrix is:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
void addMatrices(int a[MAX_SIZE][MAX_SIZE], int b[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    printf("\nAdding the matrices:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

// Function to multiply two matrices
void multiplyMatrices(int a[MAX_SIZE][MAX_SIZE], int b[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rowsA, int colsA, int colsB) {
    printf("\nMultiplying the matrices:\n");
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            result[i][j] = 0; // Initialize the result element
            for (int k = 0; k < colsA; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

// Function to transpose a matrix
void transposeMatrix(int matrix[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    printf("\nTransposing the matrix:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}

// Main function
int main() {
    // Set size of matrices
    int rowsA = 3, colsA = 3, rowsB = 3, colsB = 3;

    // Declare matrices
    int matrixA[MAX_SIZE][MAX_SIZE];
    int matrixB[MAX_SIZE][MAX_SIZE];
    int resultAdd[MAX_SIZE][MAX_SIZE];
    int resultMult[MAX_SIZE][MAX_SIZE];
    int resultTrans[MAX_SIZE][MAX_SIZE];

    // Seed the random number generator
    srand((unsigned int)time(NULL));

    // Fill and print the first matrix
    fillMatrix(matrixA, rowsA, colsA);
    printMatrix(matrixA, rowsA, colsA);

    // Fill and print the second matrix
    fillMatrix(matrixB, rowsB, colsB);
    printMatrix(matrixB, rowsB, colsB);

    // Add the two matrices
    addMatrices(matrixA, matrixB, resultAdd, rowsA, colsA);
    printMatrix(resultAdd, rowsA, colsA);

    // Multiply the two matrices
    multiplyMatrices(matrixA, matrixB, resultMult, rowsA, colsA, colsB);
    printMatrix(resultMult, rowsA, colsB);

    // Transpose the first matrix
    transposeMatrix(matrixA, resultTrans, rowsA, colsA);
    printMatrix(resultTrans, colsA, rowsA);  // Note the switch of rows and cols for printing

    return 0;
}