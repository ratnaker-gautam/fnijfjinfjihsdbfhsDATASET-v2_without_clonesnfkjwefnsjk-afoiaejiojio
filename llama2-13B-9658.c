//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 1000
#define M 100

struct complex {
    double real;
    double imag;
};

struct matrix {
    int rows;
    int cols;
    struct complex **data;
};

void init_matrix(struct matrix *m, int r, int c) {
    m->rows = r;
    m->cols = c;
    m->data = malloc(r * sizeof(struct complex *) * c);
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            m->data[i * c + j] = malloc(sizeof(struct complex));
            m->data[i * c + j]->real = (i + j) % 2 ? 1.0 : 0.0;
            m->data[i * c + j]->imag = (i + j) % 2 ? 1.0 : 0.0;
        }
    }
}

void free_matrix(struct matrix *m) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            free(m->data[i * m->cols + j]);
        }
    }
    free(m->data);
}

void complex_add(struct complex *a, struct complex *b) {
    a->real += b->real;
    a->imag += b->imag;
}

void complex_sub(struct complex *a, struct complex *b) {
    a->real -= b->real;
    a->imag -= b->imag;
}

void complex_mul(struct complex *a, struct complex *b) {
    a->real += b->real * b->real;
    a->imag += b->imag * b->imag;
    a->real += b->real * b->imag;
}

void complex_div(struct complex *a, struct complex *b) {
    if (b->real == 0.0 && b->imag == 0.0) {
        printf("Division by zero! (%f + %fi) / (%f + %fi)\n", a->real, a->imag, b->real, b->imag);
    } else {
        a->real /= b->real;
        a->imag /= b->imag;
    }
}

void benchmark_complex_ops(struct matrix *a, struct matrix *b) {
    struct timeval start, end;
    gettimeofday(&start, NULL);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            complex_add(a->data[i * a->cols + j], b->data[i * b->cols + j]);
            complex_sub(a->data[i * a->cols + j], b->data[i * b->cols + j]);
            complex_mul(a->data[i * a->cols + j], b->data[i * b->cols + j]);
            complex_div(a->data[i * a->cols + j], b->data[i * b->cols + j]);
        }
    }
    gettimeofday(&end, NULL);
    double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000;
    printf("Elapsed time: %f seconds\n", elapsed_time);
}

int main() {
    struct matrix a, b;
    init_matrix(&a, N, M);
    init_matrix(&b, N, M);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            a.data[i * a.cols + j]->real = (i + j) % 2 ? 1.0 : 0.0;
            a.data[i * a.cols + j]->imag = (i + j) % 2 ? 1.0 : 0.0;
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            b.data[i * b.cols + j]->real = (i + j) % 2 ? 1.0 : 0.0;
            b.data[i * b.cols + j]->imag = (i + j) % 2 ? 1.0 : 0.0;
        }
    }
    benchmark_complex_ops(&a, &b);
    free_matrix(&a);
    free_matrix(&b);
    return 0;
}