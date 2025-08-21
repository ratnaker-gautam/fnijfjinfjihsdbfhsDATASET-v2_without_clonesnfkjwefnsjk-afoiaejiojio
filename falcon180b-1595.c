//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 3
#define COL 3

// Function to print the matrix
void printMatrix(int matrix[ROW][COL]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
void addMatrix(int matrix1[ROW][COL], int matrix2[ROW][COL], int result[ROW][COL]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

// Function to subtract two matrices
void subtractMatrix(int matrix1[ROW][COL], int matrix2[ROW][COL], int result[ROW][COL]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            result[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }
}

// Function to multiply two matrices
void multiplyMatrix(int matrix1[ROW][COL], int matrix2[COL][ROW], int result[ROW][COL]) {
    int i, j, k;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            result[i][j] = 0;
            for (k = 0; k < ROW; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

// Function to transpose a matrix
void transposeMatrix(int matrix[ROW][COL], int result[COL][ROW]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}

// Function to get a random matrix
void getRandomMatrix(int matrix[ROW][COL]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

int main() {
    int matrix1[ROW][COL], matrix2[ROW][COL], result[ROW][COL], transpose[COL][ROW];

    // Get two random matrices
    getRandomMatrix(matrix1);
    getRandomMatrix(matrix2);

    // Print the matrices
    printf("Matrix 1:\n");
    printMatrix(matrix1);
    printf("Matrix 2:\n");
    printMatrix(matrix2);

    // Add the matrices
    addMatrix(matrix1, matrix2, result);
    printf("Sum:\n");
    printMatrix(result);

    // Subtract the matrices
    subtractMatrix(matrix1, matrix2, result);
    printf("Difference:\n");
    printMatrix(result);

    // Multiply the matrices
    multiplyMatrix(matrix1, matrix2, result);
    printf("Product:\n");
    printMatrix(result);

    // Transpose the matrices
    transposeMatrix(matrix1, transpose);
    printf("Transpose of Matrix 1:\n");
    printMatrix(transpose);

    return 0;
}