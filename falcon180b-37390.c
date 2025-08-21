//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef struct {
    char *name;
    int (*func)(void);
    double time;
} benchmark_t;

int fibonacci(void) {
    int a = 0, b = 1, c;
    for (int i = 0; i < 1000000; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return a;
}

int factorial(void) {
    int n = 10, res = 1;
    for (int i = 2; i <= n; i++) {
        res *= i;
    }
    return res;
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    int runs = 10;
    benchmark_t benchmarks[] = {{"Fibonacci", fibonacci, 0}, {"Factorial", factorial, 0}};

    printf("Benchmarking...\n");
    for (int i = 0; i < runs; i++) {
        for (int j = 0; j < sizeof(benchmarks) / sizeof(benchmark_t); j++) {
            clock_t start = clock();
            benchmarks[j].func();
            clock_t end = clock();
            double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
            if (i == 0) {
                benchmarks[j].time = elapsed;
            } else {
                benchmarks[j].time = (benchmarks[j].time + elapsed) / 2;
            }
            printf("%s: %.6f seconds\n", benchmarks[j].name, benchmarks[j].time);
        }
    }

    return 0;
}