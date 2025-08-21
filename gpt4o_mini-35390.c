//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
void inputMatrix(int rows, int cols, int matrix[rows][cols]);
void displayMatrix(int rows, int cols, int matrix[rows][cols]);
void addMatrices(int rows, int cols, int matrixA[rows][cols], int matrixB[rows][cols], int result[rows][cols]);
void multiplyMatrices(int rowsA, int colsA, int matrixA[rowsA][colsA], int colsB, int matrixB[colsA][colsB], int result[rowsA][colsB]);
void transposeMatrix(int rows, int cols, int matrix[rows][cols], int result[cols][rows]);

// Main function
int main() {
    int rowsA, colsA, rowsB, colsB;

    // Input dimensions for matrix A
    printf("Enter rows and columns for Matrix A: ");
    scanf("%d %d", &rowsA, &colsA);
    
    // Input dimensions for matrix B
    printf("Enter rows and columns for Matrix B: ");
    scanf("%d %d", &rowsB, &colsB);
    
    // Ensure matrices can be added and multiplied
    if (rowsA != rowsB || colsA != colsB) {
        printf("Matrices must have the same dimensions for addition.\n");
        return 1;
    }
    if (colsA != rowsB) {
        printf("Number of columns of Matrix A must equal number of rows of Matrix B for multiplication.\n");
        return 1;
    }

    // Declare matrices
    int matrixA[rowsA][colsA];
    int matrixB[rowsB][colsB];
    int sum[rowsA][colsA];
    int product[rowsA][colsB];
    int transposeA[colsA][rowsA];
    int transposeB[colsB][rowsB];
    
    // Input matrix A
    printf("Input elements for Matrix A:\n");
    inputMatrix(rowsA, colsA, matrixA);
    
    // Input matrix B
    printf("Input elements for Matrix B:\n");
    inputMatrix(rowsB, colsB, matrixB);

    // Display the matrices
    printf("\nMatrix A:\n");
    displayMatrix(rowsA, colsA, matrixA);
    
    printf("\nMatrix B:\n");
    displayMatrix(rowsB, colsB, matrixB);

    // Perform addition
    addMatrices(rowsA, colsA, matrixA, matrixB, sum);
    
    printf("\nSum of Matrix A and Matrix B:\n");
    displayMatrix(rowsA, colsA, sum);

    // Perform multiplication
    multiplyMatrices(rowsA, colsA, matrixA, colsB, matrixB, product);
    
    printf("\nProduct of Matrix A and Matrix B:\n");
    displayMatrix(rowsA, colsB, product);

    // Transpose matrices
    transposeMatrix(rowsA, colsA, matrixA, transposeA);
    transposeMatrix(rowsB, colsB, matrixB, transposeB);

    printf("\nTranspose of Matrix A:\n");
    displayMatrix(colsA, rowsA, transposeA);
    
    printf("\nTranspose of Matrix B:\n");
    displayMatrix(colsB, rowsB, transposeB);

    return 0;
}

// Function to input a matrix
void inputMatrix(int rows, int cols, int matrix[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("Element [%d][%d]: ", i + 1, j + 1);
            scanf("%d", &matrix[i][j]);
        }
    }
}

// Function to display a matrix
void displayMatrix(int rows, int cols, int matrix[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
void addMatrices(int rows, int cols, int matrixA[rows][cols], int matrixB[rows][cols], int result[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = matrixA[i][j] + matrixB[i][j];
        }
    }
}

// Function to multiply two matrices
void multiplyMatrices(int rowsA, int colsA, int matrixA[rowsA][colsA], int colsB, int matrixB[colsA][colsB], int result[rowsA][colsB]) {
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            result[i][j] = 0; // Initialize the element
            for (int k = 0; k < colsA; k++) {
                result[i][j] += matrixA[i][k] * matrixB[k][j];
            }
        }
    }
}

// Function to transpose a matrix
void transposeMatrix(int rows, int cols, int matrix[rows][cols], int result[cols][rows]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}