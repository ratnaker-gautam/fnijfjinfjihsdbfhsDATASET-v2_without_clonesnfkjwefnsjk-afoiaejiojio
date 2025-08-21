//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: optimized
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 100000
#define M 1000

struct vec {
    int64_t data[N];
};

void init_vec(struct vec *v) {
    int i;
    for (i = 0; i < N; i++) {
        v->data[i] = i % M;
    }
}

void add_op(struct vec *a, struct vec *b) {
    int i;
    for (i = 0; i < N; i++) {
        a->data[i] += b->data[i];
    }
}

void mul_op(struct vec *a, int64_t b) {
    int i;
    for (i = 0; i < N; i++) {
        a->data[i] *= b;
    }
}

void print_vec(struct vec *v) {
    int i;
    for (i = 0; i < N; i++) {
        printf("%ld ", v->data[i]);
    }
    printf("\n");
}

int main() {
    struct vec a, b, c;
    init_vec(&a);
    init_vec(&b);
    init_vec(&c);

    for (int i = 0; i < M; i++) {
        add_op(&a, &b);
        mul_op(&a, i);
        print_vec(&a);
    }

    return 0;
}