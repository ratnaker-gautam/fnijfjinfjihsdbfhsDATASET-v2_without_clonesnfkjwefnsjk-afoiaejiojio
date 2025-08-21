//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 1000
#define M 10000
#define OPERATIONS 5

typedef struct {
    int a, b, c;
} operation_t;

operation_t operations[M];

void init_operations() {
    int i;
    for (i = 0; i < M; i++) {
        operations[i].a = rand() % N;
        operations[i].b = rand() % N;
        operations[i].c = rand() % N;
    }
}

void execute_operation(operation_t *op) {
    int result = 0;
    switch (op->a + op->b) {
        case 2: result = op->a + op->b; break;
        case 3: result = op->a * op->b; break;
        case 4: result = op->a - op->b; break;
        case 5: result = op->a / op->b; break;
        case 6: result = op->a % op->b; break;
        default: result = 0; break;
    }
    op->c = result;
}

void benchmark(int n) {
    int i;
    clock_t start, end;
    double time_taken;

    init_operations();

    start = clock();
    for (i = 0; i < n; i++) {
        execute_operation(&operations[i % M]);
    }
    end = clock();

    time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Operations per second: %f\n", (double)n / time_taken);
}

int main() {
    int i;

    for (i = 0; i < M; i++) {
        execute_operation(&operations[i]);
    }

    benchmark(N);

    return 0;
}