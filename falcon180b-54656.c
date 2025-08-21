//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 3
#define COL 3

void print_matrix(int matrix[ROW][COL]) {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void add_matrices(int matrix1[ROW][COL], int matrix2[ROW][COL], int result[ROW][COL]) {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void subtract_matrices(int matrix1[ROW][COL], int matrix2[ROW][COL], int result[ROW][COL]) {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            result[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }
}

void multiply_matrices(int matrix1[ROW][COL], int matrix2[ROW][COL], int result[ROW][COL]) {
    int i, j, k;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            result[i][j] = 0;
            for(k=0; k<COL; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

void transpose_matrix(int matrix[ROW][COL], int result[COL][ROW]) {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}

void main() {
    srand(time(NULL));
    int matrix1[ROW][COL], matrix2[ROW][COL], result[ROW][COL], transpose[COL][ROW];

    // Fill matrices with random values
    for(int i=0; i<ROW; i++) {
        for(int j=0; j<COL; j++) {
            matrix1[i][j] = rand() % 10;
            matrix2[i][j] = rand() % 10;
        }
    }

    // Print the original matrices
    printf("Matrix 1:\n");
    print_matrix(matrix1);
    printf("\nMatrix 2:\n");
    print_matrix(matrix2);

    // Add the matrices
    add_matrices(matrix1, matrix2, result);
    printf("\nAddition of matrices:\n");
    print_matrix(result);

    // Subtract the matrices
    subtract_matrices(matrix1, matrix2, result);
    printf("\nSubtraction of matrices:\n");
    print_matrix(result);

    // Multiply the matrices
    multiply_matrices(matrix1, matrix2, result);
    printf("\nMultiplication of matrices:\n");
    print_matrix(result);

    // Transpose the matrices
    transpose_matrix(matrix1, transpose);
    printf("\nTranspose of matrix:\n");
    print_matrix(transpose);
}