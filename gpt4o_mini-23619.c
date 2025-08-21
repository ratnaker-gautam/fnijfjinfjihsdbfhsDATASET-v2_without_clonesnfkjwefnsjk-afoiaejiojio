//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_SIZE 5

// Function prototypes
void generateMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]);
void displayMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]);
void addMatrices(int a[MATRIX_SIZE][MATRIX_SIZE], int b[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]);
void multiplyMatrices(int a[MATRIX_SIZE][MATRIX_SIZE], int b[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]);

int main() {
    int matrixA[MATRIX_SIZE][MATRIX_SIZE];
    int matrixB[MATRIX_SIZE][MATRIX_SIZE];
    int resultAdd[MATRIX_SIZE][MATRIX_SIZE];
    int resultMul[MATRIX_SIZE][MATRIX_SIZE];

    // Seed for random number generation
    srand(time(NULL));

    // Generate random matrices
    generateMatrix(matrixA);
    generateMatrix(matrixB);

    // Display original matrices
    printf("Matrix A (Synthwave Vision):\n");
    displayMatrix(matrixA);
    printf("\nMatrix B (Neon Soul):\n");
    displayMatrix(matrixB);

    // Perform addition
    addMatrices(matrixA, matrixB, resultAdd);
    printf("\nResult of A + B (Cyborg Harmony):\n");
    displayMatrix(resultAdd);

    // Perform multiplication
    multiplyMatrices(matrixA, matrixB, resultMul);
    printf("\nResult of A * B (Digital Overdrive):\n");
    displayMatrix(resultMul);

    return 0;
}

void generateMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrix[i][j] = rand() % 10; // Random values between 0 and 9
        }
    }
}

void displayMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("%2d ", matrix[i][j]); // Formatting for display
        }
        printf("\n");
    }
}

void addMatrices(int a[MATRIX_SIZE][MATRIX_SIZE], int b[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = a[i][j] + b[i][j]; // Element-wise addition
        }
    }
}

void multiplyMatrices(int a[MATRIX_SIZE][MATRIX_SIZE], int b[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = 0; // Initialize result
            for (int k = 0; k < MATRIX_SIZE; k++) {
                result[i][j] += a[i][k] * b[k][j]; // Matrix multiplication logic
            }
        }
    }
}