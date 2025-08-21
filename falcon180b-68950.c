//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define ROW 3
#define COL 4

void multiply(int matrix1[ROW][COL], int matrix2[ROW][COL], int result[ROW][COL]) {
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

void transpose(int matrix[ROW][COL], int result[COL][ROW]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            result[j][i] = matrix[i][j];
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

int main() {
    int matrix1[ROW][COL] = {{1, 2, 3}, {4, 5, 6}};
    int matrix2[ROW][COL] = {{7, 8}, {9, 10}, {11, 12}};
    int result[ROW][COL];

    printf("Matrix 1:\n");
    print_matrix(matrix1);

    printf("Matrix 2:\n");
    print_matrix(matrix2);

    multiply(matrix1, matrix2, result);

    printf("Result:\n");
    print_matrix(result);

    int transpose_result[COL][ROW];
    transpose(matrix1, transpose_result);

    printf("Transpose of Matrix 1:\n");
    print_matrix(transpose_result);

    return 0;
}