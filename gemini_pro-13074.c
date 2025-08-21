//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define ROWS 3
#define COLS 3

// Function to add two matrices
void addMatrices(int mat1[][COLS], int mat2[][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            mat1[i][j] += mat2[i][j];
        }
    }
}

// Function to subtract two matrices
void subtractMatrices(int mat1[][COLS], int mat2[][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            mat1[i][j] -= mat2[i][j];
        }
    }
}

// Function to multiply two matrices
void multiplyMatrices(int mat1[][COLS], int mat2[][COLS]) {
    int i, j, k;
    int mul[ROWS][COLS];

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            mul[i][j] = 0;
            for (k = 0; k < COLS; k++) {
                mul[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }

    // Copy the result back to mat1
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            mat1[i][j] = mul[i][j];
        }
    }
}

// Function to print a matrix
void printMatrix(int mat[][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Define two matrices
    int mat1[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int mat2[ROWS][COLS] = {{10, 11, 12}, {13, 14, 15}, {16, 17, 18}};

    // Add the two matrices
    addMatrices(mat1, mat2);

    // Print the result
    printf("Sum of the two matrices:\n");
    printMatrix(mat1);

    // Subtract the two matrices
    subtractMatrices(mat1, mat2);

    // Print the result
    printf("Difference of the two matrices:\n");
    printMatrix(mat1);

    // Multiply the two matrices
    multiplyMatrices(mat1, mat2);

    // Print the result
    printf("Product of the two matrices:\n");
    printMatrix(mat1);

    return 0;
}