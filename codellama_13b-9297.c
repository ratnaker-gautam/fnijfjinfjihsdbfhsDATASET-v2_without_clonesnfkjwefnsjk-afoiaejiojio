//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define N 100

void init_matrix(int *matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i * size + j] = rand() % 100;
        }
    }
}

void print_matrix(int *matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", matrix[i * size + j]);
        }
        printf("\n");
    }
}

void transpose_matrix(int *matrix, int size) {
    int temp;
    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size; j++) {
            temp = matrix[i * size + j];
            matrix[i * size + j] = matrix[j * size + i];
            matrix[j * size + i] = temp;
        }
    }
}

void multiply_matrix(int *matrix1, int *matrix2, int size) {
    int result[size][size];
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = 0;
            for (int k = 0; k < size; k++) {
                result[i][j] += matrix1[i * size + k] * matrix2[k * size + j];
            }
        }
    }
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix1[i * size + j] = result[i][j];
        }
    }
}

int main() {
    int matrix1[N][N];
    int matrix2[N][N];
    int result[N][N];
    srand(time(NULL));
    init_matrix((int *)matrix1, N);
    init_matrix((int *)matrix2, N);
    print_matrix((int *)matrix1, N);
    print_matrix((int *)matrix2, N);
    transpose_matrix((int *)matrix1, N);
    print_matrix((int *)matrix1, N);
    multiply_matrix((int *)matrix1, (int *)matrix2, N);
    print_matrix((int *)matrix1, N);
    return 0;
}