//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void initMatrix(int matrix[][COLS], int size);
void printMatrix(int matrix[][COLS], int size);
int matrixMultiplication(int a[][COLS], int b[][COLS], int c[][COLS], int size);

int main() {
    int a[ROWS][COLS], b[ROWS][COLS], c[ROWS][COLS];
    clock_t start, end;
    double time_spent;

    initMatrix(a, ROWS);
    initMatrix(b, ROWS);

    start = clock();
    matrixMultiplication(a, b, c, ROWS);
    end = clock();

    printMatrix(a, ROWS);
    printf("\n");
    printMatrix(b, ROWS);
    printf("\n");
    printMatrix(c, ROWS);
    printf("\n");

    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Matrix multiplication took %f seconds.\n", time_spent);

    free(a);
    free(b);
    free(c);

    return 0;
}

void initMatrix(int matrix[][COLS], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < COLS; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

void printMatrix(int matrix[][COLS], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int matrixMultiplication(int a[][COLS], int b[][COLS], int c[][COLS], int size) {
    int i, j, k;

    for (i = 0; i < size; i++) {
        for (j = 0; j < COLS; j++) {
            c[i][j] = 0;
            for (k = 0; k < COLS; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    return 0;
}