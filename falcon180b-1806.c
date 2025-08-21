//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_VALUE 100

void generate_matrix(int matrix[MAX_ROWS][MAX_COLS]);
void print_matrix(int matrix[MAX_ROWS][MAX_COLS]);
void multiply_matrices(int matrix1[MAX_ROWS][MAX_COLS], int matrix2[MAX_ROWS][MAX_COLS], int result[MAX_ROWS][MAX_COLS]);

int main() {
    int matrix1[MAX_ROWS][MAX_COLS], matrix2[MAX_ROWS][MAX_COLS], result[MAX_ROWS][MAX_COLS];
    int i, j, k;

    srand(time(NULL));

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            matrix1[i][j] = rand() % MAX_VALUE;
            matrix2[i][j] = rand() % MAX_VALUE;
        }
    }

    printf("Matrix 1:\n");
    print_matrix(matrix1);

    printf("Matrix 2:\n");
    print_matrix(matrix2);

    multiply_matrices(matrix1, matrix2, result);

    printf("Result:\n");
    print_matrix(result);

    return 0;
}

void generate_matrix(int matrix[MAX_ROWS][MAX_COLS]) {
    int i, j;

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            matrix[i][j] = rand() % MAX_VALUE;
        }
    }
}

void print_matrix(int matrix[MAX_ROWS][MAX_COLS]) {
    int i, j;

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void multiply_matrices(int matrix1[MAX_ROWS][MAX_COLS], int matrix2[MAX_ROWS][MAX_COLS], int result[MAX_ROWS][MAX_COLS]) {
    int i, j, k;

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            result[i][j] = 0;
            for (k = 0; k < MAX_ROWS; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}