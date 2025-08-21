//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: curious
#include <stdio.h>
#define ROWS 4
#define COLS 4

int main() {
    int matrix1[ROWS][COLS] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
    int matrix2[ROWS][COLS] = {{2, 4, 6, 8}, {10, 12, 14, 16}, {18, 20, 22, 24}, {26, 28, 30, 32}};
    int sum_matrix[ROWS][COLS];

    // Addition
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            sum_matrix[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }

    // Printing the sum matrix
    printf("Sum Matrix:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d\t", sum_matrix[i][j]);
        }
        printf("\n");
    }

    // Subtraction
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            sum_matrix[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }

    // Printing the difference matrix
    printf("\nDifference Matrix:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d\t", sum_matrix[i][j]);
        }
        printf("\n");
    }

    // Multiplication
    int product_matrix[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            product_matrix[i][j] = 0;
            for (int k = 0; k < COLS; k++) {
                product_matrix[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }

    // Printing the product matrix
    printf("\nProduct Matrix:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d\t", product_matrix[i][j]);
        }
        printf("\n");
    }

    // Transpose
    int transpose_matrix[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            transpose_matrix[j][i] = matrix1[i][j];
        }
    }

    // Printing the transpose matrix
    printf("\nTranspose Matrix:\n");
    for (int i = 0; i < COLS; i++) {
        for (int j = 0; j < ROWS; j++) {
            printf("%d\t", transpose_matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}