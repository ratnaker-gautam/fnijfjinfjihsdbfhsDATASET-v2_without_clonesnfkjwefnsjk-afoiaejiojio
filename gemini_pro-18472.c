//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define ROWS 3
#define COLS 3

// Function to add two matrices
void matrix_add(int m1[ROWS][COLS], int m2[ROWS][COLS], int res[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            res[i][j] = m1[i][j] + m2[i][j];
        }
    }
}

// Function to subtract two matrices
void matrix_subtract(int m1[ROWS][COLS], int m2[ROWS][COLS], int res[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            res[i][j] = m1[i][j] - m2[i][j];
        }
    }
}

// Function to multiply two matrices
void matrix_multiply(int m1[ROWS][COLS], int m2[ROWS][COLS], int res[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            res[i][j] = 0;
            for (int k = 0; k < COLS; k++) {
                res[i][j] += m1[i][k] * m2[k][j];
            }
        }
    }
}

// Function to find the transpose of a matrix
void matrix_transpose(int m[ROWS][COLS], int res[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            res[j][i] = m[i][j];
        }
    }
}

// Function to print a matrix
void matrix_print(int m[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", m[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the first matrix
    int m1[ROWS][COLS] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    // Initialize the second matrix
    int m2[ROWS][COLS] = {
        {10, 11, 12},
        {13, 14, 15},
        {16, 17, 18}
    };

    // Initialize the result matrix
    int res[ROWS][COLS];

    // Add the two matrices
    matrix_add(m1, m2, res);

    // Print the result
    printf("The sum of the two matrices is:\n");
    matrix_print(res);

    // Subtract the two matrices
    matrix_subtract(m1, m2, res);

    // Print the result
    printf("The difference of the two matrices is:\n");
    matrix_print(res);

    // Multiply the two matrices
    matrix_multiply(m1, m2, res);

    // Print the result
    printf("The product of the two matrices is:\n");
    matrix_print(res);

    // Find the transpose of the first matrix
    matrix_transpose(m1, res);

    // Print the result
    printf("The transpose of the first matrix is:\n");
    matrix_print(res);

    return 0;
}