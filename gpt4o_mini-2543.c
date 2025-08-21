//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

void fillMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols);
void displayMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols);
void addMatrices(int matrix1[MAX_SIZE][MAX_SIZE], int matrix2[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols);
void multiplyMatrices(int matrix1[MAX_SIZE][MAX_SIZE], int matrix2[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows1, int cols1, int rows2, int cols2);
void transposeMatrix(int matrix[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols);
void surpriseMessage(const char *message);

int main() {
    srand(time(0)); // Seed for random number generation

    int matrix1[MAX_SIZE][MAX_SIZE], matrix2[MAX_SIZE][MAX_SIZE];
    int result[MAX_SIZE][MAX_SIZE] = {0};
    int rows1, cols1, rows2, cols2;

    // Surprise! We are initializing the sizes of the matrices randomly!
    rows1 = rand() % MAX_SIZE + 1; // Random size between 1 and MAX_SIZE
    cols1 = rand() % MAX_SIZE + 1;
    rows2 = rand() % MAX_SIZE + 1;
    cols2 = rand() % MAX_SIZE + 1;

    surpriseMessage("Initializing Matrix 1...");
    fillMatrix(matrix1, rows1, cols1);
    displayMatrix(matrix1, rows1, cols1);

    surpriseMessage("Initializing Matrix 2...");
    fillMatrix(matrix2, rows2, cols2);
    displayMatrix(matrix2, rows2, cols2);

    // Addition (only if dimensions are compatible)
    if (rows1 == rows2 && cols1 == cols2) {
        surpriseMessage("Adding Matrices...");
        addMatrices(matrix1, matrix2, result, rows1, cols1);
        displayMatrix(result, rows1, cols1);
    } else {
        surpriseMessage("Oops! Matrix addition requires equal dimensions!");
    }

    // Multiplication (only if dimensions are compatible)
    if (cols1 == rows2) {
        surpriseMessage("Multiplying Matrices...");
        multiplyMatrices(matrix1, matrix2, result, rows1, cols1, rows2, cols2);
        displayMatrix(result, rows1, cols2);
    } else {
        surpriseMessage("Oops! Matrix multiplication requires compatible dimensions!");
    }

    // Transpose
    surpriseMessage("Transposing Matrix 1...");
    transposeMatrix(matrix1, result, rows1, cols1);
    displayMatrix(result, cols1, rows1);

    return 0;
}

void fillMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 10; // Random numbers between 0-9
        }
    }
}

void displayMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    printf("Matrix (%d x %d):\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void addMatrices(int matrix1[MAX_SIZE][MAX_SIZE], int matrix2[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void multiplyMatrices(int matrix1[MAX_SIZE][MAX_SIZE], int matrix2[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows1, int cols1, int rows2, int cols2) {
    for (int i = 0; i < rows1; i++) {
        for (int j = 0; j < cols2; j++) {
            for (int k = 0; k < cols1; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

void transposeMatrix(int matrix[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}

void surpriseMessage(const char *message) {
    printf("\n🎉 Surprise! %s 🎉\n\n", message);
}