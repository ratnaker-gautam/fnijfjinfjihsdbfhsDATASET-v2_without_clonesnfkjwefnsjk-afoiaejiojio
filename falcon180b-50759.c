//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/mman.h>
#include <sys/wait.h>

typedef struct {
    char *name;
    int (*run)(void);
} benchmark;

void run_benchmarks(benchmark *b, int count, int iterations) {
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < iterations; j++) {
            b[i].run();
        }
    }
}

int fibonacci(void) {
    int a = 0, b = 1, c;
    for (int i = 0; i < 1000000; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return 0;
}

int factorial(void) {
    int n, result = 1;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

int main() {
    benchmark b[] = {
        {"Fibonacci", fibonacci},
        {"Factorial", factorial}
    };
    int count = sizeof(b) / sizeof(benchmark);
    int iterations = 100000;
    run_benchmarks(b, count, iterations);
    return 0;
}