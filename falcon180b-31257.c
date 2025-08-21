//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000

double a[SIZE][SIZE];
double b[SIZE][SIZE];
double c[SIZE][SIZE];

void init_matrix(double matrix[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            matrix[i][j] = rand() % 10;
        }
    }
}

void print_matrix(double matrix[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%lf ", matrix[i][j]);
        }
        printf("\n");
    }
}

void matrix_multiply(double matrix1[SIZE][SIZE], double matrix2[SIZE][SIZE], double result[SIZE][SIZE]) {
    int i, j, k;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            result[i][j] = 0;
            for (k = 0; k < SIZE; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

int main(int argc, char *argv[]) {
    int i, j;
    double start_time, end_time;

    srand(time(NULL));

    init_matrix(a);
    init_matrix(b);

    printf("Matrix A:\n");
    print_matrix(a);

    printf("Matrix B:\n");
    print_matrix(b);

    start_time = clock();
    for (i = 0; i < 10; i++) {
        matrix_multiply(a, b, c);
    }
    end_time = clock();

    printf("Result:\n");
    print_matrix(c);

    printf("Time taken: %lf seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}