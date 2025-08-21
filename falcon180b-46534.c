//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ROW 3
#define COL 3
#define MAX_SIZE 10

void generate_matrix(int matrix[ROW][COL]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            matrix[i][j] = rand() % MAX_SIZE;
        }
    }
}

void print_matrix(int matrix[ROW][COL]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void transpose_matrix(int matrix[ROW][COL], int result[COL][ROW]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}

void add_matrices(int matrix1[ROW][COL], int matrix2[ROW][COL], int result[ROW][COL]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void subtract_matrices(int matrix1[ROW][COL], int matrix2[ROW][COL], int result[ROW][COL]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            result[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }
}

void multiply_matrices(int matrix1[ROW][COL], int matrix2[COL][ROW], int result[ROW][COL]) {
    int i, j, k;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            result[i][j] = 0;
            for (k = 0; k < ROW; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

int main() {
    int matrix1[ROW][COL], matrix2[ROW][COL], result[ROW][COL];
    srand(time(NULL));
    generate_matrix(matrix1);
    generate_matrix(matrix2);
    print_matrix(matrix1);
    print_matrix(matrix2);
    transpose_matrix(matrix1, result);
    printf("Transposed Matrix:\n");
    print_matrix(result);
    add_matrices(matrix1, matrix2, result);
    printf("Sum of Matrices:\n");
    print_matrix(result);
    subtract_matrices(matrix1, matrix2, result);
    printf("Difference of Matrices:\n");
    print_matrix(result);
    multiply_matrices(matrix1, matrix2, result);
    printf("Product of Matrices:\n");
    print_matrix(result);
    return 0;
}