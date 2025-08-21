//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: energetic
/*
 * Matrix Operations Example Program
 *
 * This program demonstrates how to perform various matrix operations in C.
 * It includes matrix addition, multiplication, and transposition.
 */

#include <stdio.h>

// Function to add two matrices
void add_matrices(int a[3][3], int b[3][3], int c[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            c[i][j] = a[i][j] + b[i][j];
        }
    }
}

// Function to multiply two matrices
void multiply_matrices(int a[3][3], int b[3][3], int c[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            c[i][j] = 0;
            for (int k = 0; k < 3; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

// Function to transpose a matrix
void transpose_matrix(int a[3][3], int b[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            b[i][j] = a[j][i];
        }
    }
}

int main() {
    // Define two matrices
    int a[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    int b[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    // Add the matrices
    int c[3][3];
    add_matrices(a, b, c);
    printf("Matrix addition: \n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }

    // Multiply the matrices
    int d[3][3];
    multiply_matrices(a, b, d);
    printf("Matrix multiplication: \n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", d[i][j]);
        }
        printf("\n");
    }

    // Transpose the matrices
    int e[3][3];
    transpose_matrix(a, e);
    printf("Matrix transpose: \n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", e[i][j]);
        }
        printf("\n");
    }

    return 0;
}