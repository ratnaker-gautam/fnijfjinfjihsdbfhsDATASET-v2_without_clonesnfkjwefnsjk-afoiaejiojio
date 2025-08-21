//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10

void init_matrix(int mat[][COL], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            mat[i][j] = rand() % 100;
        }
    }
}

void print_matrix(int mat[][COL], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

void sum_matrices(int mat1[][COL], int mat2[][COL], int res[][COL], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            res[i][j] = mat1[i][j] + mat2[i][j];
        }
    }
}

void multiply_matrices(int mat1[][COL], int mat2[][COL], int res[][COL], int size) {
    int i, j, k;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            res[i][j] = 0;
            for (k = 0; k < size; k++) {
                res[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }
}

void transpose_matrix(int mat[][COL], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            mat[j][i] = mat[i][j];
        }
    }
}

int main() {
    int mat1[ROW][COL], mat2[ROW][COL], res[ROW][COL];
    int i, j;

    srand(time(NULL));

    init_matrix(mat1, ROW);
    init_matrix(mat2, ROW);

    printf("Matrix 1:\n");
    print_matrix(mat1, ROW);

    printf("Matrix 2:\n");
    print_matrix(mat2, ROW);

    sum_matrices(mat1, mat2, res, ROW);
    printf("Sum of matrices:\n");
    print_matrix(res, ROW);

    multiply_matrices(mat1, mat2, res, ROW);
    printf("Product of matrices:\n");
    print_matrix(res, ROW);

    transpose_matrix(mat1, ROW);
    printf("Transpose of matrix 1:\n");
    print_matrix(mat1, ROW);

    return 0;
}