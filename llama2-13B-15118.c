//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Matrix operations
void print_matrix(int mat[10][10]);
void add_matrices(int mat1[10][10], int mat2[10][10], int result[10][10]);
void multiply_matrices(int mat1[10][10], int mat2[10][10], int result[10][10]);

int main() {
    int mat1[10][10] = {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}};
    int mat2[10][10] = {{11, 12, 13, 14, 15, 16, 17, 18, 19, 20}};
    int result[10][10];

    // Print the input matrices
    print_matrix(mat1);
    print_matrix(mat2);

    // Add the matrices element-wise
    add_matrices(mat1, mat2, result);

    // Print the result matrix
    print_matrix(result);

    // Multiply the matrices element-wise
    multiply_matrices(mat1, mat2, result);

    // Print the result matrix
    print_matrix(result);

    return 0;
}

// Print a matrix
void print_matrix(int mat[10][10]) {
    int i, j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

// Add two matrices element-wise
void add_matrices(int mat1[10][10], int mat2[10][10], int result[10][10]) {
    int i, j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            result[i][j] = mat1[i][j] + mat2[i][j];
        }
    }
}

// Multiply two matrices element-wise
void multiply_matrices(int mat1[10][10], int mat2[10][10], int result[10][10]) {
    int i, j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            int sum = 0;

            for (int k = 0; k < 10; k++) {
                sum += mat1[i][k] * mat2[k][j];
            }

            result[i][j] = sum;
        }
    }
}