//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>

#define N 100000

struct complex {
    int64_t real;
    int64_t imag;
};

struct array {
    int64_t *data;
    size_t size;
};

void init_array(struct array *a) {
    a->data = calloc(N, sizeof(int64_t));
    a->size = N;
}

void add_complex(struct array *a, struct complex c) {
    int64_t i, j;
    for (i = 0; i < N; i++) {
        a->data[i] += c.real;
        for (j = 0; j < N; j++) {
            a->data[i * N + j] += c.imag;
        }
    }
}

void print_array(struct array *a) {
    int64_t i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%ld ", a->data[i * N + j]);
        }
        printf("\n");
    }
}

int main() {
    struct array a;
    struct complex c;
    int64_t i, j, k;
    clock_t start, end;

    srand(time(NULL));

    init_array(&a);

    for (i = 0; i < 10; i++) {
        c.real = rand() % 100000;
        c.imag = rand() % 100000;
        add_complex(&a, c);
    }

    start = clock();
    for (i = 0; i < 100000; i++) {
        for (j = 0; j < 10; j++) {
            for (k = 0; k < 10; k++) {
                a.data[i * 100000 + j * 100000 + k] += c.real;
            }
        }
    }
    end = clock();

    printf("Time taken: %ld.%ld seconds\n", end - start, (end - start) * 100 / CLOCKS_PER_SEC);

    print_array(&a);

    return 0;
}