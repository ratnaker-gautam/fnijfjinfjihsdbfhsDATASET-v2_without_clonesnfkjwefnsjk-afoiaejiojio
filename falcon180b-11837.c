//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define ROW 3
#define COL 3

void display(int matrix[ROW][COL]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void transpose(int matrix[ROW][COL]) {
    int i, j;
    int transpose_matrix[COL][ROW];
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            transpose_matrix[j][i] = matrix[i][j];
        }
    }
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            matrix[i][j] = transpose_matrix[i][j];
        }
    }
}

void multiply(int matrix1[ROW][COL], int matrix2[ROW][COL]) {
    int i, j, k;
    int product_matrix[ROW][COL];
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            product_matrix[i][j] = 0;
            for (k = 0; k < COL; k++) {
                product_matrix[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            matrix1[i][j] = product_matrix[i][j];
        }
    }
}

void main() {
    int matrix1[ROW][COL], matrix2[ROW][COL], result[ROW][COL];
    int i, j;

    // Initialize matrices
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            matrix1[i][j] = i + j;
            matrix2[i][j] = i - j;
        }
    }

    // Display matrices
    printf("Matrix 1:\n");
    display(matrix1);
    printf("\nMatrix 2:\n");
    display(matrix2);

    // Transpose matrix 1
    printf("\nTranspose of Matrix 1:\n");
    transpose(matrix1);
    display(matrix1);

    // Multiply matrices
    multiply(matrix1, matrix2);
    printf("\nProduct of Matrices:\n");
    display(matrix1);

    return 0;
}