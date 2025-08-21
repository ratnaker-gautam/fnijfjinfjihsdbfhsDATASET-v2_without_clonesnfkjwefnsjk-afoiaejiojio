//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 1024
#define N 512

typedef struct {
    int rows;
    int cols;
    int *data;
} Matrix;

Matrix *create_matrix(int rows, int cols) {
    Matrix *m = (Matrix *)calloc(1, sizeof(Matrix));
    m->rows = rows;
    m->cols = cols;
    m->data = (int *)calloc(rows * cols, sizeof(int));
    return m;
}

void free_matrix(Matrix *m) {
    free(m->data);
    free(m);
}

void print_matrix(Matrix *m) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            printf("%d ", m->data[i * m->cols + j]);
        }
        printf("\n");
    }
}

Matrix *add_matrices(Matrix *a, Matrix *b) {
    Matrix *c = create_matrix(a->rows, b->cols);
    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < b->cols; j++) {
            c->data[i * c->cols + j] = a->data[i * a->cols + j] + b->data[j];
        }
    }
    return c;
}

Matrix *multiply_matrices(Matrix *a, Matrix *b) {
    Matrix *c = create_matrix(a->rows, b->cols * a->cols);
    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < b->cols; j++) {
            for (int k = 0; k < a->cols; k++) {
                c->data[i * c->cols + j * a->cols + k] =
                    a->data[i * a->cols + k] * b->data[j * b->cols + k];
            }
        }
    }
    return c;
}

int main() {
    Matrix *a = create_matrix(M, N);
    Matrix *b = create_matrix(M, N);
    Matrix *c = multiply_matrices(a, b);
    print_matrix(c);
    free_matrix(c);
    free_matrix(a);
    free_matrix(b);
    return 0;
}