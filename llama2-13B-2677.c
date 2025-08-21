//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 5 // size of the matrix

// matrix operations functions
void print_matrix(float *matrix, int size);
void add_matrices(float *matrix1, float *matrix2, float *result, int size);
void mult_matrices(float *matrix1, float *matrix2, float *result, int size);
void transpose_matrix(float *matrix, int size);

// main function
int main() {
    // create matrices
    float matrix1[M][M] = {
        {1, 2, 3, 4, 5},
        {6, 7, 8, 9, 10},
        {11, 12, 13, 14, 15},
        {16, 17, 18, 19, 20},
        {21, 22, 23, 24, 25}
    };

    float matrix2[M][M] = {
        {21, 22, 23, 24, 25},
        {16, 17, 18, 19, 20},
        {11, 12, 13, 14, 15},
        {6, 7, 8, 9, 10},
        {1, 2, 3, 4, 5}
    };

    // perform operations
    float result[M][M];
    add_matrices(matrix1, matrix2, result, M);
    mult_matrices(matrix1, matrix2, result, M);
    transpose_matrix(matrix1, M);

    // print results
    print_matrix(result, M);

    return 0;
}

// print matrix function
void print_matrix(float *matrix, int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            printf("%.2f ", matrix[i * size + j]);
        }
        printf("\n");
    }
}

// add matrices function
void add_matrices(float *matrix1, float *matrix2, float *result, int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            result[i * size + j] = matrix1[i * size + j] + matrix2[i * size + j];
        }
    }
}

// mult matrices function
void mult_matrices(float *matrix1, float *matrix2, float *result, int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            int k;
            for (k = 0; k < size; k++) {
                result[i * size + j] += matrix1[i * size + k] * matrix2[k * size + j];
            }
        }
    }
}

// transpose matrix function
void transpose_matrix(float *matrix, int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            int k;
            for (k = 0; k < size; k++) {
                float temp = matrix[k * size + j];
                matrix[k * size + j] = matrix[i * size + k];
                matrix[i * size + k] = temp;
            }
        }
    }
}