//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 3
#define COL 3

void generate_matrix(int mat[][COL]) {
    srand(time(NULL));
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            mat[i][j] = rand() % 10;
        }
    }
}

void print_matrix(int mat[][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

void transpose_matrix(int mat[][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

void multiply_matrices(int mat1[][COL], int mat2[][COL], int result[][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            result[i][j] = 0;
            for (int k = 0; k < ROW; k++) {
                result[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }
}

int main() {
    int mat1[ROW][COL], mat2[ROW][COL], result[ROW][COL];

    generate_matrix(mat1);
    generate_matrix(mat2);

    printf("Matrix 1:\n");
    print_matrix(mat1);

    printf("Matrix 2:\n");
    print_matrix(mat2);

    multiply_matrices(mat1, mat2, result);

    printf("Result:\n");
    print_matrix(result);

    return 0;
}