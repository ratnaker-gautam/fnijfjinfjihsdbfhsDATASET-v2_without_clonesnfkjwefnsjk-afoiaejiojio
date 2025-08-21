//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Define the number of rows and columns in the matrices
#define ROWS 3
#define COLS 3

// Define the matrices
int matrixA[ROWS][COLS] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9}
};

int matrixB[ROWS][COLS] = {
    {10, 11, 12},
    {13, 14, 15},
    {16, 17, 18}
};

int resultMatrix[ROWS][COLS];

// Function to add two matrices
void addMatrices(int[][COLS], int[][COLS], int[][COLS]);

// Function to subtract two matrices
void subtractMatrices(int[][COLS], int[][COLS], int[][COLS]);

// Function to multiply two matrices
void multiplyMatrices(int[][COLS], int[][COLS], int[][COLS]);

// Function to print a matrix
void printMatrix(int[][COLS]);

int main() {
    // Add the two matrices
    addMatrices(matrixA, matrixB, resultMatrix);

    // Print the result matrix
    printf("The sum of the two matrices is:\n");
    printMatrix(resultMatrix);

    // Subtract the two matrices
    subtractMatrices(matrixA, matrixB, resultMatrix);

    // Print the result matrix
    printf("The difference of the two matrices is:\n");
    printMatrix(resultMatrix);

    // Multiply the two matrices
    multiplyMatrices(matrixA, matrixB, resultMatrix);

    // Print the result matrix
    printf("The product of the two matrices is:\n");
    printMatrix(resultMatrix);

    return 0;
}

void addMatrices(int matrixA[][COLS], int matrixB[][COLS], int resultMatrix[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            resultMatrix[i][j] = matrixA[i][j] + matrixB[i][j];
        }
    }
}

void subtractMatrices(int matrixA[][COLS], int matrixB[][COLS], int resultMatrix[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            resultMatrix[i][j] = matrixA[i][j] - matrixB[i][j];
        }
    }
}

void multiplyMatrices(int matrixA[][COLS], int matrixB[][COLS], int resultMatrix[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            resultMatrix[i][j] = 0;
            for (int k = 0; k < ROWS; k++) {
                resultMatrix[i][j] += matrixA[i][k] * matrixB[k][j];
            }
        }
    }
}

void printMatrix(int matrix[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}