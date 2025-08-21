//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define ROWS 3
#define COLUMNS 4

void printMatrix(int matrix[ROWS][COLUMNS]) {
    printf("Matrix:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int matrix1[ROWS][COLUMNS], int matrix2[ROWS][COLUMNS], int result[ROWS][COLUMNS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void subtractMatrices(int matrix1[ROWS][COLUMNS], int matrix2[ROWS][COLUMNS], int result[ROWS][COLUMNS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            result[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }
}

void multiplyMatrices(int matrix1[ROWS][COLUMNS], int matrix2[COLUMNS][ROWS], int result[ROWS][ROWS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < ROWS; j++) {
            result[i][j] = 0;
            for (int k = 0; k < COLUMNS; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

int main() {
    // Initialize the matrices
    int matrix1[ROWS][COLUMNS] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12}
    };

    int matrix2[ROWS][COLUMNS] = {
        {10, 11, 12, 13},
        {14, 15, 16, 17},
        {18, 19, 20, 21}
    };

    int result[ROWS][COLUMNS];

    // Add the matrices
    addMatrices(matrix1, matrix2, result);
    printMatrix(result);

    // Subtract the matrices
    subtractMatrices(matrix1, matrix2, result);
    printMatrix(result);

    // Multiply the matrices
    multiplyMatrices(matrix1, matrix2, result);
    printMatrix(result);

    return 0;
}