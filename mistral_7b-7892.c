//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 45

long long fib_recursive(int n);
long long fib_iterative(int n);

int main() {
    clock_t start, end;
    double time_recursive, time_iterative;

    printf("Fibonacci number using recursion: %lld\n", fib_recursive(N));
    start = clock();
    printf("Fibonacci number using iteration: %lld\n", fib_iterative(N));
    end = clock();

    time_recursive = ((double)(start - clock()) / CLOCKS_PER_SEC);
    time_iterative = ((double)(end - start) / CLOCKS_PER_SEC);

    printf("Time taken by recursive method: %f seconds\n", time_recursive);
    printf("Time taken by iterative method: %f seconds\n", time_iterative);

    if (time_recursive > time_iterative) {
        printf("Recursive method is slower than iterative method.\n");
    } else {
        printf("Recursive method is faster than iterative method.\n");
    }

    return 0;
}

long long fib_recursive(int n) {
    if (n <= 1) {
        return n;
    }
    return fib_recursive(n - 1) + fib_recursive(n - 2);
}

long long fib_iterative(int n) {
    long long fib_n_1 = 0, fib_n_2 = 1, fib_n;

    for (int i = 0; i < n; i++) {
        fib_n = fib_n_1 + fib_n_2;
        fib_n_1 = fib_n_2;
        fib_n_2 = fib_n;
    }

    return fib_n;
}