//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: active
#include <stdio.h>
#include <stdlib.h>

void printMatrix(int rows, int cols, int matrix[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d\t", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void addMatrices(int rows, int cols, int A[rows][cols], int B[rows][cols], int result[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = A[i][j] + B[i][j];
        }
    }
}

void subtractMatrices(int rows, int cols, int A[rows][cols], int B[rows][cols], int result[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = A[i][j] - B[i][j];
        }
    }
}

void multiplyMatrices(int rowsA, int colsA, int colsB, int A[rowsA][colsA], int B[colsA][colsB], int result[rowsA][colsB]) {
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            result[i][j] = 0;
            for (int k = 0; k < colsA; k++) {
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

void transposeMatrix(int rows, int cols, int A[rows][cols], int result[cols][rows]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j][i] = A[i][j];
        }
    }
}

int main() {
    int rows, cols;

    printf("Welcome to the Matrix Operations Program!\n");
    printf("Enter the number of rows for the matrices: ");
    scanf("%d", &rows);
    printf("Enter the number of columns for the matrices: ");
    scanf("%d", &cols);

    int A[rows][cols];
    int B[rows][cols];
    int result[rows][cols];
    int transpose[cols][rows];

    printf("Enter elements for Matrix A:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("Element [%d][%d]: ", i, j);
            scanf("%d", &A[i][j]);
        }
    }

    printf("Enter elements for Matrix B:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("Element [%d][%d]: ", i, j);
            scanf("%d", &B[i][j]);
        }
    }

    addMatrices(rows, cols, A, B, result);
    printf("Result of A + B:\n");
    printMatrix(rows, cols, result);

    subtractMatrices(rows, cols, A, B, result);
    printf("Result of A - B:\n");
    printMatrix(rows, cols, result);

    printf("Matrix A is now multiplied by Matrix B.\n");
    int colsB;
    printf("Enter the number of columns for Matrix B (for multiplication): ");
    scanf("%d", &colsB);
    int B_mult[cols][colsB];
    int multi_result[rows][colsB];

    printf("Enter elements for Matrix B for multiplication:\n");
    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < colsB; j++) {
            printf("Element [%d][%d]: ", i, j);
            scanf("%d", &B_mult[i][j]);
        }
    }

    multiplyMatrices(rows, cols, colsB, A, B_mult, multi_result);
    printf("Result of A * B:\n");
    printMatrix(rows, colsB, multi_result);

    transposeMatrix(rows, cols, A, transpose);
    printf("Transpose of Matrix A:\n");
    printMatrix(cols, rows, transpose);

    return 0;
}