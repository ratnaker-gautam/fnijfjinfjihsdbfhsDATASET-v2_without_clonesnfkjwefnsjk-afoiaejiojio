//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void print_matrix(int matrix[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int matrix_a[ROWS][COLS];
    int matrix_b[ROWS][COLS];

    // Initialize matrix A with random numbers between 0 and 100
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix_a[i][j] = rand() % 101;
        }
    }

    // Initialize matrix B with random numbers between 0 and 100
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix_b[i][j] = rand() % 101;
        }
    }

    // Print matrices A and B
    printf("Matrix A:\n");
    print_matrix(matrix_a);
    printf("Matrix B:\n");
    print_matrix(matrix_b);

    // Add matrices A and B
    int matrix_c[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix_c[i][j] = matrix_a[i][j] + matrix_b[i][j];
        }
    }

    // Print matrix C
    printf("Matrix C (A + B):\n");
    print_matrix(matrix_c);

    // Subtract matrix B from matrix A
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix_a[i][j] -= matrix_b[i][j];
        }
    }

    // Print matrix A after subtraction
    printf("Matrix A - B:\n");
    print_matrix(matrix_a);

    // Multiply matrices A and B
    int matrix_d[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix_d[i][j] = 0;
            for (int k = 0; k < COLS; k++) {
                matrix_d[i][j] += matrix_a[i][k] * matrix_b[k][j];
            }
        }
    }

    // Print matrix D (A * B)
    printf("Matrix D (A * B):\n");
    print_matrix(matrix_d);

    return 0;
}