//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 50

typedef struct {
    int data[N][N];
} matrix;

void generate_matrix(matrix *a, int n);
void multiply(matrix *a, matrix *b, matrix *result, int n);
void print_matrix(const matrix *m, const char *name);

int main() {
    clock_t start, end;
    double time_elapsed;
    matrix a, b, result;

    generate_matrix(&a, N);
    generate_matrix(&b, N);

    start = clock();
    multiply(&a, &b, &result, N);
    end = clock();

    time_elapsed = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time elapsed: %.12fs\n", time_elapsed);
    print_matrix(&result, "Result");

    free_matrix(&a);
    free_matrix(&b);
    free_matrix(&result);

    return 0;
}

void generate_matrix(matrix *m, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            m->data[i][j] = i >= j ? fib(i + j) : fib(j + i);
        }
    }
}

void multiply(matrix *a, matrix *b, matrix *result, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result->data[i][j] = 0;
            for (int k = 0; k < n; k++) {
                result->data[i][j] += a->data[i][k] * b->data[k][j];
            }
        }
    }
}

void print_matrix(const matrix *m, const char *name) {
    printf("%s:\n", name);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%5d", m->data[i][j]);
        }
        printf("\n");
    }
}

void free_matrix(matrix *m) {
    free(m->data);
    free(m);
}

int fib(int n) {
    if (n <= 1)
        return n;
    return fib(n - 1) + fib(n - 2);
}