//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int matrixA[SIZE][SIZE];
int matrixB[SIZE][SIZE];
int sum[SIZE][SIZE];

void generateRandomMatrix(int matrix[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = rand() % 10;
        }
    }
}

void printMatrix(int matrix[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void matrixMultiplication(int matrixA[][SIZE], int matrixB[][SIZE], int sum[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            for (int k = 0; k < SIZE; k++) {
                sum[i][j] += matrixA[i][k] * matrixB[k][j];
            }
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Matrix A:\n");
    generateRandomMatrix(matrixA);
    printMatrix(matrixA);

    printf("\nMatrix B:\n");
    generateRandomMatrix(matrixB);
    printMatrix(matrixB);

    matrixMultiplication(matrixA, matrixB, sum);

    printf("\nSum:\n");
    printMatrix(sum);

    return 0;
}