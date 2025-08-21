//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define BENCHMARK_REPEATS 1000
#define BENCHMARK_FUNCTION_1(name, func) \
    do { \
        int i; \
        for (i = 0; i < BENCHMARK_REPEATS; i++) { \
            func; \
        } \
    } while (0)

#define BENCHMARK_FUNCTION_2(name, func) \
    do { \
        int i; \
        for (i = 0; i < BENCHMARK_REPEATS; i++) { \
            func; \
        } \
    } while (0)

void benchmark_add(void) {
    int a = 0, b = 0;
    BENCHMARK_FUNCTION_1(a, b = a + b);
}

void benchmark_subtract(void) {
    int a = 0, b = 0;
    BENCHMARK_FUNCTION_1(a, b = a - b);
}

void benchmark_multiply(void) {
    int a = 0, b = 0;
    BENCHMARK_FUNCTION_1(a, b = a * b);
}

void benchmark_divide(void) {
    int a = 0, b = 0;
    BENCHMARK_FUNCTION_1(a, b = a / b);
}

void benchmark_modulo(void) {
    int a = 0, b = 0;
    BENCHMARK_FUNCTION_1(a, b = a % b);
}

void benchmark_pow(void) {
    int a = 0, b = 0;
    BENCHMARK_FUNCTION_1(a, b = pow(a, b));
}

void benchmark_sin(void) {
    int a = 0;
    BENCHMARK_FUNCTION_1(a, sin(a));
}

void benchmark_cos(void) {
    int a = 0;
    BENCHMARK_FUNCTION_1(a, cos(a));
}

void benchmark_tan(void) {
    int a = 0;
    BENCHMARK_FUNCTION_1(a, tan(a));
}

int main(void) {
    srand(time(NULL));
    int i;
    for (i = 0; i < BENCHMARK_REPEATS; i++) {
        benchmark_add();
        benchmark_subtract();
        benchmark_multiply();
        benchmark_divide();
        benchmark_modulo();
        benchmark_pow();
        benchmark_sin();
        benchmark_cos();
        benchmark_tan();
    }
    return 0;
}