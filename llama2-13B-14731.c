//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 1024
#define N 1024

typedef struct {
    int rows;
    int cols;
    double *data;
} matrix_t;

matrix_t *create_matrix(int rows, int cols) {
    matrix_t *mat = (matrix_t *)calloc(1, sizeof(matrix_t));
    mat->rows = rows;
    mat->cols = cols;
    mat->data = (double *)calloc(rows * cols, sizeof(double));
    return mat;
}

void free_matrix(matrix_t *mat) {
    free(mat->data);
    free(mat);
}

void print_matrix(matrix_t *mat) {
    int i, j;
    for (i = 0; i < mat->rows; i++) {
        for (j = 0; j < mat->cols; j++) {
            printf("%.2f ", mat->data[i * mat->cols + j]);
        }
        printf("\n");
    }
}

matrix_t *add_matrices(matrix_t *mat1, matrix_t *mat2) {
    matrix_t *res = create_matrix(mat1->rows, mat2->cols);
    int i, j, k;
    for (i = 0; i < mat1->rows; i++) {
        for (j = 0; j < mat2->cols; j++) {
            res->data[i * res->cols + j] = mat1->data[i * mat1->cols + j] + mat2->data[j * mat2->rows + i];
        }
    }
    return res;
}

matrix_t *multiply_matrices(matrix_t *mat1, matrix_t *mat2) {
    matrix_t *res = create_matrix(mat1->rows, mat2->rows);
    int i, j, k;
    for (i = 0; i < mat1->rows; i++) {
        for (j = 0; j < mat2->rows; j++) {
            double sum = 0;
            for (k = 0; k < mat1->cols; k++) {
                sum += mat1->data[i * mat1->cols + k] * mat2->data[k * mat2->cols + j];
            }
            res->data[i * res->cols + j] = sum;
        }
    }
    return res;
}

int main() {
    matrix_t *mat1 = create_matrix(M, N);
    matrix_t *mat2 = create_matrix(M, N);
    matrix_t *res = add_matrices(mat1, mat2);
    print_matrix(res);
    free_matrix(res);
    return 0;
}