//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 100000
#define M 1000

struct complex {
    double real;
    double imag;
};

struct matrix {
    int rows;
    int cols;
    struct complex *elems;
};

void init_matrix(struct matrix *m, int r, int c) {
    m->rows = r;
    m->cols = c;
    m->elems = calloc(r * c, sizeof(struct complex));
}

void free_matrix(struct matrix *m) {
    free(m->elems);
}

void add_matrix(struct matrix *a, struct matrix *b) {
    int i, j, k;
    for (i = 0; i < a->rows; i++) {
        for (j = 0; j < a->cols; j++) {
            for (k = 0; k < b->cols; k++) {
                a->elems[i * a->cols + j].real += b->elems[k * b->rows + i].real;
                a->elems[i * a->cols + j].imag += b->elems[k * b->rows + i].imag;
            }
        }
    }
}

void print_matrix(struct matrix *m) {
    int i, j;
    for (i = 0; i < m->rows; i++) {
        for (j = 0; j < m->cols; j++) {
            printf("%.2f + %.2fi ", m->elems[i * m->cols + j].real,
                   m->elems[i * m->cols + j].imag);
        }
        printf("\n");
    }
}

int main() {
    struct matrix a, b, c;
    init_matrix(&a, N, N);
    init_matrix(&b, N, N);
    init_matrix(&c, N, N);

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            a.elems[i * a.cols + j].real = i * j;
            a.elems[i * a.cols + j].imag = 0;
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            b.elems[i * b.cols + j].real = i * j + 1;
            b.elems[i * b.cols + j].imag = 0;
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            c.elems[i * c.cols + j].real = a.elems[i * a.cols + j].real +
                                                  b.elems[i * b.cols + j].real;
            c.elems[i * c.cols + j].imag = a.elems[i * a.cols + j].imag +
                                                  b.elems[i * b.cols + j].imag;
        }
    }

    print_matrix(&c);

    return 0;
}