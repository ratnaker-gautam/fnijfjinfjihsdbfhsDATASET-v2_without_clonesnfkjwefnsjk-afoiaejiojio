//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define N 3 // Size of the matrices

void printMatrix(int matrix[N][N]);
void addMatrices(int a[N][N], int b[N][N], int result[N][N], int row, int col);
void multiplyMatrices(int a[N][N], int b[N][N], int result[N][N], int rowA, int colA, int rowB, int colB, int row, int col);

int main() {
    int matrixA[N][N] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    int matrixB[N][N] = {
        {9, 8, 7},
        {6, 5, 4},
        {3, 2, 1}
    };

    int result[N][N];

    printf("Matrix A:\n");
    printMatrix(matrixA);

    printf("Matrix B:\n");
    printMatrix(matrixB);

    // Add matrices
    printf("Result of addition (A + B):\n");
    addMatrices(matrixA, matrixB, result, 0, 0);
    printMatrix(result);

    // Multiply matrices
    printf("Result of multiplication (A * B):\n");
    multiplyMatrices(matrixA, matrixB, result, N, N, N, N, 0, 0);
    printMatrix(result);

    return 0;
}

void printMatrix(int matrix[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void addMatrices(int a[N][N], int b[N][N], int result[N][N], int row, int col) {
    if (row >= N) return; // Base case for rows
    if (col >= N) {
        addMatrices(a, b, result, row + 1, 0); // Move to the next row
        return;
    }
    result[row][col] = a[row][col] + b[row][col];
    addMatrices(a, b, result, row, col + 1); // Move to the next column
}

void multiplyMatrices(int a[N][N], int b[N][N], int result[N][N], int rowA, int colA, int rowB, int colB, int row, int col) {
    if (row >= rowA) return; // Base case for rows
    if (col >= colB) {
        multiplyMatrices(a, b, result, rowA, colA, rowB, colB, row + 1, 0); // Move to the next row
        return;
    }

    result[row][col] = 0; // Initialize result cell
    for (int k = 0; k < colA; k++) {
        result[row][col] += a[row][k] * b[k][col]; // Calculate the value
    }

    multiplyMatrices(a, b, result, rowA, colA, rowB, colB, row, col + 1); // Move to the next column
}