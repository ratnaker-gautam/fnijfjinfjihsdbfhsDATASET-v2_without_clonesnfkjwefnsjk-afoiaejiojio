//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_SIZE 4
#define VALUE_RANGE 100

// Function to generate a random matrix
void generateMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrix[i][j] = rand() % VALUE_RANGE;
        }
    }
}

// Function to print the matrix in a stylish cyberpunk manner
void printMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    printf("\n=== The Neon Matrix ===\n");
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("| %-3d ", matrix[i][j]);
        }
        printf("|\n");
    }
    printf("=======================\n");
}

// Function to add two matrices
void addMatrices(int matrixA[MATRIX_SIZE][MATRIX_SIZE], int matrixB[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = matrixA[i][j] + matrixB[i][j];
        }
    }
}

// Function to multiply two matrices
void multiplyMatrices(int matrixA[MATRIX_SIZE][MATRIX_SIZE], int matrixB[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = 0;
            for (int k = 0; k < MATRIX_SIZE; k++) {
                result[i][j] += matrixA[i][k] * matrixB[k][j];
            }
        }
    }
}

// Function to transpose a matrix
void transposeMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    int matrixA[MATRIX_SIZE][MATRIX_SIZE];
    int matrixB[MATRIX_SIZE][MATRIX_SIZE];
    int resultantMatrix[MATRIX_SIZE][MATRIX_SIZE];
    int transposedMatrix[MATRIX_SIZE][MATRIX_SIZE];

    // Generate random matrices
    generateMatrix(matrixA);
    generateMatrix(matrixB);

    // Print out the original matrices
    printf("=== Source Matrix A ===\n");
    printMatrix(matrixA);
    printf("=== Source Matrix B ===\n");
    printMatrix(matrixB);

    // Matrix Addition
    addMatrices(matrixA, matrixB, resultantMatrix);
    printf("=== Matrix A + Matrix B ===\n");
    printMatrix(resultantMatrix);

    // Matrix Multiplication
    multiplyMatrices(matrixA, matrixB, resultantMatrix);
    printf("=== Matrix A * Matrix B ===\n");
    printMatrix(resultantMatrix);

    // Transpose of Matrix A
    transposeMatrix(matrixA, transposedMatrix);
    printf("=== Transpose of Matrix A ===\n");
    printMatrix(transposedMatrix);

    // Glow effects on the console (for Cyberpunk style)
    printf("\nInitiating Neon Visual Effects...\n");
    for (int i = 0; i < 3; i++) {
        printf("\e[1;32mLoading...\e[0m\n");
        sleep(1); // Simulate loading
        printf("\e[1;33mCalibrating...\e[0m\n");
        sleep(1); // Simulate calibration
        printf("\e[1;34mActivating Matrix Systems...\e[0m\n");
        sleep(1); // Simulate activation
    }
    printf("\e[1;35mAll systems are operational. Ready for the Cyberpunk Interfacing!\e[0m\n");

    return 0;
}