//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void generate_matrix(int mat[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            mat[i][j] = rand() % 100;
        }
    }
}

void print_matrix(int mat[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

void transpose_matrix(int mat[ROWS][COLS]) {
    int trans[COLS][ROWS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            trans[j][i] = mat[i][j];
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            mat[i][j] = trans[i][j];
        }
    }
}

void multiply_matrices(int mat1[ROWS][COLS], int mat2[ROWS][COLS]) {
    int res[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            res[i][j] = 0;
            for (int k = 0; k < ROWS; k++) {
                res[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            mat1[i][j] = res[i][j];
        }
    }
}

int main() {
    int mat1[ROWS][COLS], mat2[ROWS][COLS];
    generate_matrix(mat1);
    generate_matrix(mat2);
    printf("Matrix 1:\n");
    print_matrix(mat1);
    printf("Matrix 2:\n");
    print_matrix(mat2);
    transpose_matrix(mat1);
    printf("Transpose of Matrix 1:\n");
    print_matrix(mat1);
    multiply_matrices(mat1, mat2);
    printf("Product of Matrices:\n");
    print_matrix(mat1);
    return 0;
}