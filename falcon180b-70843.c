//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10

void init_matrix(int matrix[ROW][COL]) {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            matrix[i][j] = rand() % 100;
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

int **multiply_matrices(int matrix1[ROW][COL], int matrix2[ROW][COL]) {
    int i, j, k;
    int **result = (int **)malloc(ROW * sizeof(int *));
    for (i = 0; i < ROW; i++) {
        result[i] = (int *)malloc(COL * sizeof(int));
    }
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            result[i][j] = 0;
            for (k = 0; k < ROW; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
    return result;
}

int main() {
    srand(time(NULL));

    int matrix1[ROW][COL], matrix2[ROW][COL], result[ROW][COL];

    init_matrix(matrix1);
    init_matrix(matrix2);

    printf("Matrix 1:\n");
    print_matrix(matrix1);

    printf("Matrix 2:\n");
    print_matrix(matrix2);

    int **product = multiply_matrices(matrix1, matrix2);

    printf("Product of matrices:\n");
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", product[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < ROW; i++) {
        free(product[i]);
    }
    free(product);

    return 0;
}