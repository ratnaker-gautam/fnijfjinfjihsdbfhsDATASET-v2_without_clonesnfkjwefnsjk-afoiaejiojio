//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MATRIX_ROWS 5
#define MATRIX_COLS 4

// Function prototypes
void print_matrix(float matrix[MATRIX_ROWS][MATRIX_COLS]);
void add_matrices(float matrix1[MATRIX_ROWS][MATRIX_COLS], float matrix2[MATRIX_ROWS][MATRIX_COLS]);
void multiply_matrices(float matrix1[MATRIX_ROWS][MATRIX_COLS], float matrix2[MATRIX_ROWS][MATRIX_COLS]);

// Global variables
float matrix1[MATRIX_ROWS][MATRIX_COLS] = {
    {1.0, 2.0, 3.0, 4.0},
    {5.0, 6.0, 7.0, 8.0},
    {9.0, 10.0, 11.0, 12.0},
    {13.0, 14.0, 15.0, 16.0},
    {17.0, 18.0, 19.0, 20.0}
};

float matrix2[MATRIX_ROWS][MATRIX_COLS] = {
    {21.0, 22.0, 23.0, 24.0},
    {25.0, 26.0, 27.0, 28.0},
    {29.0, 30.0, 31.0, 32.0},
    {33.0, 34.0, 35.0, 36.0},
    {37.0, 38.0, 39.0, 40.0}
};

int main() {
    // Print the initial matrix
    print_matrix(matrix1);

    // Add two matrices
    add_matrices(matrix1, matrix2);

    // Print the result
    print_matrix(matrix1);

    // Multiply two matrices
    multiply_matrices(matrix1, matrix2);

    // Print the result
    print_matrix(matrix1);

    return 0;
}

// Function to print a matrix
void print_matrix(float matrix[MATRIX_ROWS][MATRIX_COLS]) {
    int i, j;

    for (i = 0; i < MATRIX_ROWS; i++) {
        for (j = 0; j < MATRIX_COLS; j++) {
            printf("%.2f ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
void add_matrices(float matrix1[MATRIX_ROWS][MATRIX_COLS], float matrix2[MATRIX_ROWS][MATRIX_COLS]) {
    int i, j;

    for (i = 0; i < MATRIX_ROWS; i++) {
        for (j = 0; j < MATRIX_COLS; j++) {
            matrix1[i][j] += matrix2[i][j];
        }
    }
}

// Function to multiply two matrices
void multiply_matrices(float matrix1[MATRIX_ROWS][MATRIX_COLS], float matrix2[MATRIX_ROWS][MATRIX_COLS]) {
    int i, j, k;

    for (i = 0; i < MATRIX_ROWS; i++) {
        for (j = 0; j < MATRIX_COLS; j++) {
            float sum = 0;

            for (k = 0; k < MATRIX_COLS; k++) {
                sum += matrix1[i][k] * matrix2[k][j];
            }

            matrix1[i][j] = sum;
        }
    }
}