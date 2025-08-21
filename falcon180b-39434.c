//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10

void generate_matrix(int matrix[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

void print_matrix(int matrix[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void transpose_matrix(int matrix[ROW][COL]) {
    int new_matrix[COL][ROW];
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            new_matrix[j][i] = matrix[i][j];
        }
    }
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            matrix[i][j] = new_matrix[i][j];
        }
    }
}

void add_matrices(int matrix1[ROW][COL], int matrix2[ROW][COL], int result[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void subtract_matrices(int matrix1[ROW][COL], int matrix2[ROW][COL], int result[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            result[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }
}

void multiply_matrices(int matrix1[ROW][COL], int matrix2[COL][ROW], int result[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            result[i][j] = 0;
            for (int k = 0; k < ROW; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int matrix1[ROW][COL], matrix2[ROW][COL], result[ROW][COL];
    generate_matrix(matrix1);
    generate_matrix(matrix2);
    printf("Matrix 1:\n");
    print_matrix(matrix1);
    printf("Matrix 2:\n");
    print_matrix(matrix2);
    transpose_matrix(matrix1);
    printf("Transposed Matrix 1:\n");
    print_matrix(matrix1);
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