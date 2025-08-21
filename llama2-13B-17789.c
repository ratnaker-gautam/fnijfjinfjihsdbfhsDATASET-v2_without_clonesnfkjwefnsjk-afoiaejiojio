//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 1000
#define N 1000

typedef struct {
    int rows;
    int cols;
    int *data;
} matrix_t;

matrix_t *create_matrix(int rows, int cols) {
    matrix_t *mat = (matrix_t *)calloc(1, sizeof(matrix_t));
    mat->rows = rows;
    mat->cols = cols;
    mat->data = (int *)calloc(rows * cols, sizeof(int));
    return mat;
}

void print_matrix(matrix_t *mat) {
    int i, j;
    for (i = 0; i < mat->rows; i++) {
        for (j = 0; j < mat->cols; j++) {
            printf("%d ", mat->data[i * mat->cols + j]);
        }
        printf("\n");
    }
}

matrix_t *add_matrices(matrix_t *a, matrix_t *b) {
    matrix_t *c = create_matrix(a->rows, b->cols);
    int i, j, k;
    for (i = 0; i < a->rows; i++) {
        for (j = 0; j < b->cols; j++) {
            for (k = 0; k < a->cols; k++) {
                c->data[i * c->cols + j] += a->data[i * a->cols + k] + b->data[k * b->cols + j];
            }
        }
    }
    return c;
}

matrix_t *multiply_matrices(matrix_t *a, matrix_t *b) {
    matrix_t *c = create_matrix(a->rows, b->cols * a->cols);
    int i, j, k, l;
    for (i = 0; i < a->rows; i++) {
        for (j = 0; j < b->cols; j++) {
            for (k = 0; k < a->cols; k++) {
                for (l = 0; l < b->rows; l++) {
                    c->data[i * c->cols + j * a->cols + k] += a->data[i * a->cols + k] * b->data[l * b->cols + j];
                }
            }
        }
    }
    return c;
}

int main() {
    matrix_t *a, *b, *c;
    a = create_matrix(M, N);
    b = create_matrix(M, N);
    c = add_matrices(a, b);
    print_matrix(c);
    c = multiply_matrices(a, b);
    print_matrix(c);
    return 0;
}