//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

void inputMatrix(int rows, int cols, int matrix[rows][cols], const char* name) {
    printf("Enter the elements of matrix %s (%dx%d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("Element [%d][%d]: ", i, j);
            scanf("%d", &matrix[i][j]);
        }
    }
}

void displayMatrix(int rows, int cols, int matrix[rows][cols]) {
    printf("Matrix (%dx%d):\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }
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

void multiplyMatrices(int rowsA, int colsA, int A[rowsA][colsA], int rowsB, int colsB, int B[rowsB][colsB], int result[rowsA][colsB]) {
    if (colsA != rowsB) {
        printf("Cannot multiply matrices: incompatible dimensions.\n");
        exit(1);
    }
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            result[i][j] = 0; // Initialize the result element
            for (int k = 0; k < colsA; k++) {
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int main() {
    int rows, cols;
    
    printf("Enter number of rows for the matrices: ");
    scanf("%d", &rows);
    printf("Enter number of columns for the matrices: ");
    scanf("%d", &cols);
    
    int A[rows][cols], B[rows][cols], addResult[rows][cols], subResult[rows][cols];
    
    inputMatrix(rows, cols, A, "A");
    inputMatrix(rows, cols, B, "B");
    
    // Display the input matrices
    printf("\nMatrix A:\n");
    displayMatrix(rows, cols, A);
    
    printf("\nMatrix B:\n");
    displayMatrix(rows, cols, B);
    
    // Addition
    addMatrices(rows, cols, A, B, addResult);
    printf("\nMatrix A + B:\n");
    displayMatrix(rows, cols, addResult);
    
    // Subtraction
    subtractMatrices(rows, cols, A, B, subResult);
    printf("\nMatrix A - B:\n");
    displayMatrix(rows, cols, subResult);
    
    // For multiplication, we need to ask for different columns in B
    int colsB;
    printf("Enter number of columns for matrix B to perform multiplication: ");
    scanf("%d", &colsB);
    
    int Bmult[cols][colsB], multResult[rows][colsB];
    inputMatrix(cols, colsB, Bmult, "B for multiplication");
    
    // Display second matrix for multiplication
    printf("\nMatrix B for multiplication:\n");
    displayMatrix(cols, colsB, Bmult);
    
    // Multiplication
    multiplyMatrices(rows, cols, A, cols, colsB, Bmult, multResult);
    printf("\nMatrix A * B for multiplication:\n");
    displayMatrix(rows, colsB, multResult);
    
    return 0;
}