//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 5

void displayMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols);
void addMatrices(int mat1[MAX_SIZE][MAX_SIZE], int mat2[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols);
void subtractMatrices(int mat1[MAX_SIZE][MAX_SIZE], int mat2[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols);
void multiplyMatrices(int mat1[MAX_SIZE][MAX_SIZE], int mat2[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows1, int cols1, int rows2, int cols2);
void initializeRandomMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols);

int main() {
    int matA[MAX_SIZE][MAX_SIZE], matB[MAX_SIZE][MAX_SIZE], result[MAX_SIZE][MAX_SIZE];
    int rows = 3, cols = 3; // We're keeping it small; we aren't trying to impress anyone here

    printf("Welcome to the Matrix Operations Comedy Club!\n");
    printf("Where the only thing more tangled than our matrices is our humor.\n");

    // Initialize matrices with random values
    initializeRandomMatrix(matA, rows, cols);
    initializeRandomMatrix(matB, rows, cols);

    printf("\nMatrix A:\n");
    displayMatrix(matA, rows, cols);

    printf("\nMatrix B:\n");
    displayMatrix(matB, rows, cols);

    // Adding matrices
    addMatrices(matA, matB, result, rows, cols);
    printf("\nAdding Matrix A and B:\n");
    displayMatrix(result, rows, cols);

    // Subtracting matrices
    subtractMatrices(matA, matB, result, rows, cols);
    printf("\nSubtracting Matrix B from A:\n");
    displayMatrix(result, rows, cols);

    // Multiplying matrices
    printf("\nNow, let's try not to multiply our mistakes! Multiplying Matrix A and B:\n");
    multiplyMatrices(matA, matB, result, rows, cols, rows, cols);
    displayMatrix(result, rows, cols);

    printf("\nAnd there you have it, folks! Our matrices were more fun than a barrel of monkeys!\n");
    return 0;
}

void displayMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int mat1[MAX_SIZE][MAX_SIZE], int mat2[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = mat1[i][j] + mat2[i][j];
        }
    }
}

void subtractMatrices(int mat1[MAX_SIZE][MAX_SIZE], int mat2[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = mat1[i][j] - mat2[i][j];
        }
    }
}

void multiplyMatrices(int mat1[MAX_SIZE][MAX_SIZE], int mat2[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows1, int cols1, int rows2, int cols2) {
    if (cols1 != rows2) {
        printf("Nope, not multiplying! The number of columns in the first matrix isn't equal to the number of rows in the second!\n");
        return;
    }

    for (int i = 0; i < rows1; i++) {
        for (int j = 0; j < cols2; j++) {
            result[i][j] = 0; // Reset for summing
            for (int k = 0; k < cols1; k++) {
                result[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }
}

void initializeRandomMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 10; // Random values between 0 and 9
        }
    }
}