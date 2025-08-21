//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 5 // size of the matrix

// function to print a matrix
void print_matrix(int mat[M][M]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

// function to add two matrices
void add_matrices(int mat1[M][M], int mat2[M][M], int result[M][M]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            for (int k = 0; k < M; k++) {
                result[i][j] += mat1[i][k] + mat2[k][j];
            }
        }
    }
}

// function to multiply a matrix by a scalar
void multiply_matrix_by_scalar(int mat[M][M], int scalar) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            mat[i][j] *= scalar;
        }
    }
}

// function to transpose a matrix
void transpose_matrix(int mat[M][M], int result[M][M]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            result[j][i] = mat[i][j];
        }
    }
}

int main() {
    int mat1[M][M] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}},
            mat2[M][M] = {{10, 20, 30}, {40, 50, 60}, {70, 80, 90}},
            result[M][M] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
            scalar = 2;

    print_matrix(mat1);
    print_matrix(mat2);

    // add matrices
    add_matrices(mat1, mat2, result);
    print_matrix(result);

    // multiply matrix by scalar
    multiply_matrix_by_scalar(mat1, scalar);
    print_matrix(mat1);

    // transpose matrix
    transpose_matrix(mat2, result);
    print_matrix(result);

    return 0;
}