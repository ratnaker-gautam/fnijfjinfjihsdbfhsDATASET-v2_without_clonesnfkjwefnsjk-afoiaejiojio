//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: genius
// Matrix operations example program in a genius style
#include <stdio.h>
#include <stdlib.h>

#define MAT_SIZE 3

// Function to print a matrix
void print_matrix(int mat[MAT_SIZE][MAT_SIZE]) {
    for (int i = 0; i < MAT_SIZE; i++) {
        for (int j = 0; j < MAT_SIZE; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
void add_matrices(int mat1[MAT_SIZE][MAT_SIZE], int mat2[MAT_SIZE][MAT_SIZE], int result[MAT_SIZE][MAT_SIZE]) {
    for (int i = 0; i < MAT_SIZE; i++) {
        for (int j = 0; j < MAT_SIZE; j++) {
            result[i][j] = mat1[i][j] + mat2[i][j];
        }
    }
}

// Function to subtract two matrices
void subtract_matrices(int mat1[MAT_SIZE][MAT_SIZE], int mat2[MAT_SIZE][MAT_SIZE], int result[MAT_SIZE][MAT_SIZE]) {
    for (int i = 0; i < MAT_SIZE; i++) {
        for (int j = 0; j < MAT_SIZE; j++) {
            result[i][j] = mat1[i][j] - mat2[i][j];
        }
    }
}

// Function to multiply two matrices
void multiply_matrices(int mat1[MAT_SIZE][MAT_SIZE], int mat2[MAT_SIZE][MAT_SIZE], int result[MAT_SIZE][MAT_SIZE]) {
    for (int i = 0; i < MAT_SIZE; i++) {
        for (int j = 0; j < MAT_SIZE; j++) {
            int sum = 0;
            for (int k = 0; k < MAT_SIZE; k++) {
                sum += mat1[i][k] * mat2[k][j];
            }
            result[i][j] = sum;
        }
    }
}

int main() {
    int mat1[MAT_SIZE][MAT_SIZE] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int mat2[MAT_SIZE][MAT_SIZE] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int result[MAT_SIZE][MAT_SIZE];

    // Add two matrices
    add_matrices(mat1, mat2, result);
    printf("Addition of two matrices:\n");
    print_matrix(result);

    // Subtract two matrices
    subtract_matrices(mat1, mat2, result);
    printf("Subtraction of two matrices:\n");
    print_matrix(result);

    // Multiply two matrices
    multiply_matrices(mat1, mat2, result);
    printf("Multiplication of two matrices:\n");
    print_matrix(result);

    return 0;
}