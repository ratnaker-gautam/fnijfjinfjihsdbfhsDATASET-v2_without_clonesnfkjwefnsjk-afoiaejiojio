//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void generate_random_matrix(int arr[SIZE][SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            arr[i][j] = rand() % 2;
        }
    }
}

void print_matrix(int arr[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

void multiply_matrices(int arr1[SIZE][SIZE], int arr2[SIZE][SIZE], int result[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            result[i][j] = 0;
            for (int k = 0; k < SIZE; k++) {
                result[i][j] += arr1[i][k] * arr2[k][j];
            }
        }
    }
}

void add_matrices(int arr1[SIZE][SIZE], int arr2[SIZE][SIZE], int result[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            result[i][j] = arr1[i][j] ^ arr2[i][j];
        }
    }
}

void main() {
    int matrix1[SIZE][SIZE], matrix2[SIZE][SIZE], result[SIZE][SIZE];

    generate_random_matrix(matrix1);
    generate_random_matrix(matrix2);

    printf("Matrix 1:\n");
    print_matrix(matrix1);

    printf("Matrix 2:\n");
    print_matrix(matrix2);

    multiply_matrices(matrix1, matrix2, result);

    printf("Result of matrix multiplication:\n");
    print_matrix(result);

    add_matrices(matrix1, matrix2, result);

    printf("Result of matrix addition:\n");
    print_matrix(result);
}