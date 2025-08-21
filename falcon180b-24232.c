//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void print_matrix(int mat[][SIZE], int rows, int cols) {
    int i, j;
    for(i=0; i<rows; i++) {
        for(j=0; j<cols; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

void multiply_matrices(int mat1[][SIZE], int mat2[][SIZE], int res[][SIZE], int rows1, int cols1, int rows2, int cols2) {
    int i, j, k;
    for(i=0; i<rows1; i++) {
        for(j=0; j<cols2; j++) {
            res[i][j] = 0;
            for(k=0; k<cols1; k++) {
                res[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }
}

void transpose_matrix(int mat[][SIZE], int rows, int cols) {
    int i, j;
    for(i=0; i<rows; i++) {
        for(j=0; j<cols; j++) {
            mat[j][i] = mat[i][j];
        }
    }
}

void main(void) {
    srand(time(NULL)); // Initialize random seed
    int mat1[SIZE][SIZE], mat2[SIZE][SIZE], res[SIZE][SIZE], trans[SIZE][SIZE];
    int i, j;

    // Fill matrices with random numbers
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            mat1[i][j] = rand() % 100;
            mat2[i][j] = rand() % 100;
        }
    }

    // Print original matrices
    printf("Matrix 1:\n");
    print_matrix(mat1, SIZE, SIZE);
    printf("Matrix 2:\n");
    print_matrix(mat2, SIZE, SIZE);

    // Multiply matrices
    multiply_matrices(mat1, mat2, res, SIZE, SIZE, SIZE, SIZE);
    printf("Result of matrix multiplication:\n");
    print_matrix(res, SIZE, SIZE);

    // Transpose matrix 1
    printf("\nTransposing matrix 1:\n");
    transpose_matrix(mat1, SIZE, SIZE);
    print_matrix(mat1, SIZE, SIZE);

    // Transpose matrix 2
    printf("\nTransposing matrix 2:\n");
    transpose_matrix(mat2, SIZE, SIZE);
    print_matrix(mat2, SIZE, SIZE);

    // Transpose result matrix
    printf("\nTransposing result matrix:\n");
    transpose_matrix(res, SIZE, SIZE);
    print_matrix(res, SIZE, SIZE);
}