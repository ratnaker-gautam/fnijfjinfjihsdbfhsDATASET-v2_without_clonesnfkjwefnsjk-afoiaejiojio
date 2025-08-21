//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_SIZE 5
#define MAX_VALUE 10

// Function prototypes
void initializeMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]);
void printMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]);
void addMatrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]);
void multiplyMatrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]);
void cyberpunkMatrixOperations();

int main() {
    printf("Initializing the Neon Matrix...\n");
    cyberpunkMatrixOperations();
    return 0;
}

void cyberpunkMatrixOperations() {
    int matrix1[MATRIX_SIZE][MATRIX_SIZE], matrix2[MATRIX_SIZE][MATRIX_SIZE], result[MATRIX_SIZE][MATRIX_SIZE];

    // Seed random number generator
    srand(time(NULL));

    // Initialize matrices with random values
    initializeMatrix(matrix1);
    initializeMatrix(matrix2);
    
    printf("Matrix 1:\n");
    printMatrix(matrix1);
    
    printf("Matrix 2:\n");
    printMatrix(matrix2);

    // Add matrices
    addMatrices(matrix1, matrix2, result);
    printf("Result of Matrix Addition:\n");
    printMatrix(result);
    
    // Multiply matrices
    multiplyMatrices(matrix1, matrix2, result);
    printf("Result of Matrix Multiplication:\n");
    printMatrix(result);
}

void initializeMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            // Random value in the Cyberpunk world between 0 and MAX_VALUE
            matrix[i][j] = rand() % MAX_VALUE;
        }
    }
}

void printMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            // Use neon colors to enhance the cyberpunk aesthetic
            printf("\033[1;33m[%d]\033[0m ", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void multiplyMatrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = 0;
            for (int k = 0; k < MATRIX_SIZE; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}