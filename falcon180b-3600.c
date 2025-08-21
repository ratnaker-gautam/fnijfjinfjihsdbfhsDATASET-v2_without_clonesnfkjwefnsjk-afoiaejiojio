//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

void createMatrix(int matrix[MAX][MAX], int size);
void printMatrix(int matrix[MAX][MAX], int size);
void transposeMatrix(int matrix[MAX][MAX], int size);
void multiplyMatrices(int matrix1[MAX][MAX], int matrix2[MAX][MAX], int result[MAX][MAX], int size);

int main() {
    int matrix1[MAX][MAX], matrix2[MAX][MAX], result[MAX][MAX];
    int size;

    srand(time(NULL));
    size = rand() % MAX + 1;

    printf("Enter the elements of first matrix:\n");
    createMatrix(matrix1, size);
    printMatrix(matrix1, size);

    printf("\nEnter the elements of second matrix:\n");
    createMatrix(matrix2, size);
    printMatrix(matrix2, size);

    multiplyMatrices(matrix1, matrix2, result, size);
    printf("\nProduct of matrices:\n");
    printMatrix(result, size);

    return 0;
}

void createMatrix(int matrix[MAX][MAX], int size) {
    int i, j;

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            matrix[i][j] = rand() % 10;
        }
    }
}

void printMatrix(int matrix[MAX][MAX], int size) {
    int i, j;

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void transposeMatrix(int matrix[MAX][MAX], int size) {
    int i, j;
    int temp[MAX][MAX];

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            temp[j][i] = matrix[i][j];
        }
    }

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            matrix[i][j] = temp[i][j];
        }
    }
}

void multiplyMatrices(int matrix1[MAX][MAX], int matrix2[MAX][MAX], int result[MAX][MAX], int size) {
    int i, j, k;

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            result[i][j] = 0;
            for (k = 0; k < size; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}