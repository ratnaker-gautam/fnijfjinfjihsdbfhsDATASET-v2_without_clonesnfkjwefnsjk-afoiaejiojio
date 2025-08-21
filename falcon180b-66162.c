//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10

void generate_random_matrix(int mat[NUM_ROWS][NUM_COLS]) {
    srand(time(0));
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            mat[i][j] = rand() % 100;
        }
    }
}

void print_matrix(int mat[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

void transpose_matrix(int mat[NUM_ROWS][NUM_COLS], int trans[NUM_COLS][NUM_ROWS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            trans[j][i] = mat[i][j];
        }
    }
}

void multiply_matrices(int mat1[NUM_ROWS][NUM_COLS], int mat2[NUM_COLS][NUM_ROWS], int result[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            result[i][j] = 0;
            for (int k = 0; k < NUM_ROWS; k++) {
                result[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }
}

int main() {
    int mat1[NUM_ROWS][NUM_COLS], mat2[NUM_COLS][NUM_ROWS], result[NUM_ROWS][NUM_COLS];
    generate_random_matrix(mat1);
    generate_random_matrix(mat2);
    transpose_matrix(mat2, mat2);
    multiply_matrices(mat1, mat2, result);
    printf("Matrix 1:\n");
    print_matrix(mat1);
    printf("Matrix 2:\n");
    print_matrix(mat2);
    printf("Result:\n");
    print_matrix(result);
    return 0;
}