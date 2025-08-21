//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 512
#define N 512

typedef struct {
    int rows;
    int cols;
    int *data;
} Matrix;

Matrix *create_matrix(int r, int c) {
    Matrix *m = (Matrix *)calloc(1, sizeof(Matrix));
    m->rows = r;
    m->cols = c;
    m->data = (int *)calloc(r * c, sizeof(int));
    return m;
}

void print_matrix(Matrix *m) {
    int i, j;
    for (i = 0; i < m->rows; i++) {
        for (j = 0; j < m->cols; j++) {
            printf("%d ", m->data[i * m->cols + j]);
        }
        printf("\n");
    }
}

Matrix *multiply_matrices(Matrix *a, Matrix *b) {
    int i, j, k;
    Matrix *c = create_matrix(a->rows, b->cols);
    for (i = 0; i < a->rows; i++) {
        for (j = 0; j < b->cols; j++) {
            int sum = 0;
            for (k = 0; k < a->cols; k++) {
                sum += a->data[i * a->cols + k] * b->data[k * b->cols + j];
            }
            c->data[i * c->cols + j] = sum;
        }
    }
    return c;
}

int main() {
    Matrix *a = create_matrix(M, N);
    Matrix *b = create_matrix(M, N);
    Matrix *c = multiply_matrices(a, b);
    print_matrix(c);
    return 0;
}