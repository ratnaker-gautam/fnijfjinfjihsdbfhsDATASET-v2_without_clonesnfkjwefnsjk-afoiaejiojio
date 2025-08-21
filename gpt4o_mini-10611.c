//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MATRIX_SIZE 4

typedef struct {
    int row;
    int col;
    int (*A)[MATRIX_SIZE];
    int (*B)[MATRIX_SIZE];
    int (*C)[MATRIX_SIZE];
} MatrixArgs;

void* multiply(void* args) {
    MatrixArgs* matArgs = (MatrixArgs*)args;
    int sum = 0;

    for (int k = 0; k < MATRIX_SIZE; k++) {
        sum += matArgs->A[matArgs->row][k] * matArgs->B[k][matArgs->col];
    }
    
    matArgs->C[matArgs->row][matArgs->col] = sum;
    return NULL;
}

void printMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int A[MATRIX_SIZE][MATRIX_SIZE] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };

    int B[MATRIX_SIZE][MATRIX_SIZE] = {
        {16, 15, 14, 13},
        {12, 11, 10, 9},
        {8, 7, 6, 5},
        {4, 3, 2, 1}
    };

    int C[MATRIX_SIZE][MATRIX_SIZE] = {0};

    pthread_t threads[MATRIX_SIZE][MATRIX_SIZE];
    MatrixArgs matArgs[MATRIX_SIZE][MATRIX_SIZE];

    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matArgs[i][j].row = i;
            matArgs[i][j].col = j;
            matArgs[i][j].A = A;
            matArgs[i][j].B = B;
            matArgs[i][j].C = C;

            pthread_create(&threads[i][j], NULL, multiply, (void*)&matArgs[i][j]);
        }
    }

    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            pthread_join(threads[i][j], NULL);
        }
    }

    printf("Matrix A:\n");
    printMatrix(A);

    printf("Matrix B:\n");
    printMatrix(B);

    printf("Resulting Matrix C (A * B):\n");
    printMatrix(C);

    return 0;
}