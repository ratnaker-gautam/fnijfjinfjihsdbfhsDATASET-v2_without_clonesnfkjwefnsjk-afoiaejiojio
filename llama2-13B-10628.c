//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS 5
#define COLS 7

// Matrix operations
void print_matrix(float *matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%.2f ", matrix[i * cols + j]);
        }
        printf("\n");
    }
}

void add_matrices(float *matrix1, float *matrix2, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix1[i * cols + j] = matrix1[i * cols + j] + matrix2[i * cols + j];
        }
    }
}

void multiply_matrices(float *matrix1, float *matrix2, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            float sum = 0;
            for (int k = 0; k < rows; k++) {
                sum += matrix1[i * rows + k] * matrix2[k * cols + j];
            }
            matrix1[i * cols + j] = sum;
        }
    }
}

int main() {
    // Create two matrices
    float matrix1[ROWS][COLS] = {
        {1.0, 2.0, 3.0, 4.0, 5.0},
        {6.0, 7.0, 8.0, 9.0, 10.0},
        {11.0, 12.0, 13.0, 14.0, 15.0},
        {16.0, 17.0, 18.0, 19.0, 20.0},
        {21.0, 22.0, 23.0, 24.0, 25.0}
    };

    float matrix2[ROWS][COLS] = {
        {20.0, 10.0, 5.0, 15.0, 20.0},
        {10.0, 25.0, 12.0, 30.0, 20.0},
        {5.0, 12.0, 20.0, 25.0, 30.0},
        {15.0, 30.0, 25.0, 40.0, 35.0},
        {20.0, 20.0, 30.0, 35.0, 40.0}
    };

    // Add matrices
    add_matrices(matrix1, matrix2, ROWS, COLS);

    // Multiply matrices
    multiply_matrices(matrix1, matrix2, ROWS, COLS);

    // Print result
    print_matrix(matrix1, ROWS, COLS);

    return 0;
}