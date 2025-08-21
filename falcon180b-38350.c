//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the array
#define ARRAY_SIZE 10000

// Function to generate a random number between 0 and 1
double rand_double() {
    return ((double) rand() / RAND_MAX);
}

// Function to perform arithmetic operations on two matrices
void matrix_arithmetic(double *matrix1, double *matrix2, int rows, int cols) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            // Addition
            matrix1[i * cols + j] += matrix2[i * cols + j];
            // Subtraction
            matrix1[i * cols + j] -= matrix2[i * cols + j];
            // Multiplication
            matrix1[i * cols + j] *= matrix2[i * cols + j];
            // Division
            matrix1[i * cols + j] /= matrix2[i * cols + j];
        }
    }
}

int main() {
    srand(time(NULL));

    // Initialize the matrices
    double matrix1[ARRAY_SIZE], matrix2[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        matrix1[i] = rand_double();
        matrix2[i] = rand_double();
    }

    // Perform arithmetic operations on the matrices
    matrix_arithmetic(matrix1, matrix2, ARRAY_SIZE, ARRAY_SIZE);

    // Print the results
    printf("Results:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%f ", matrix1[i]);
    }
    printf("\n");

    return 0;
}