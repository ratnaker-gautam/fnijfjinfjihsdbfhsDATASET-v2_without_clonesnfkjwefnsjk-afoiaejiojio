//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: energetic
#include <stdio.h>
    #include <stdlib.h>
    #include <time.h>

    #define N 10

    void print_matrix(int mat[N][N]) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                printf("%d ", mat[i][j]);
            }
            printf("\n");
        }
    }

    void fill_matrix(int mat[N][N]) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                mat[i][j] = rand() % 10;
            }
        }
    }

    void multiply_matrix(int mat1[N][N], int mat2[N][N], int result[N][N]) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                int sum = 0;
                for (int k = 0; k < N; k++) {
                    sum += mat1[i][k] * mat2[k][j];
                }
                result[i][j] = sum;
            }
        }
    }

    int main() {
        int mat1[N][N], mat2[N][N], result[N][N];

        fill_matrix(mat1);
        fill_matrix(mat2);

        multiply_matrix(mat1, mat2, result);

        printf("Matrix 1:\n");
        print_matrix(mat1);
        printf("\n");

        printf("Matrix 2:\n");
        print_matrix(mat2);
        printf("\n");

        printf("Result:\n");
        print_matrix(result);
        printf("\n");

        return 0;
    }