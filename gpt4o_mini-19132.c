//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

void printMatrix(int matrix[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int matrix1[MAX][MAX], int matrix2[MAX][MAX], int result[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void subtractMatrices(int matrix1[MAX][MAX], int matrix2[MAX][MAX], int result[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }
}

void multiplyMatrices(int matrix1[MAX][MAX], int matrix2[MAX][MAX], int result[MAX][MAX], int r1, int c1, int c2) {
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            result[i][j] = 0;
            for (int k = 0; k < c1; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

void transposeMatrix(int matrix[MAX][MAX], int transposed[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            transposed[j][i] = matrix[i][j];
        }
    }
}

void fillMatrix(int matrix[MAX][MAX], int rows, int cols) {
    srand(time(0));  // Seed random number generator
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 20;  // Random numbers from 0 to 19
        }
    }
}

int main() {
    int matrix1[MAX][MAX], matrix2[MAX][MAX], result[MAX][MAX];
    int rows = 3, cols = 3, i, j;  // For simplicity, working with 3x3 matrices

    // Filling matrices with random values
    fillMatrix(matrix1, rows, cols);
    fillMatrix(matrix2, rows, cols);

    // Displaying the original matrices
    printf("Matrix 1:\n");
    printMatrix(matrix1, rows, cols);
    
    printf("\nMatrix 2:\n");
    printMatrix(matrix2, rows, cols);

    // Adding matrices
    addMatrices(matrix1, matrix2, result, rows, cols);
    printf("\nAddition of Matrix 1 and Matrix 2:\n");
    printMatrix(result, rows, cols);

    // Subtracting matrices
    subtractMatrices(matrix1, matrix2, result, rows, cols);
    printf("\nSubtraction of Matrix 1 from Matrix 2:\n");
    printMatrix(result, rows, cols);

    // Multiplying matrices
    printf("\nMultiplying Matrix 1 and Matrix 2:\n");
    if (cols == rows) { // Only if the matrices are square, we can multiply them
        multiplyMatrices(matrix1, matrix2, result, rows, cols, cols);
        printMatrix(result, rows, cols);
    } else {
        printf("Matrix multiplication not possible due to dimension mismatch.\n");
    }

    // Transposing a matrix
    int transposed[MAX][MAX];
    transposeMatrix(matrix1, transposed, rows, cols);
    printf("\nTranspose of Matrix 1:\n");
    printMatrix(transposed, cols, rows);
    
    return 0;
}