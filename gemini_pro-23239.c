//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define REPEATS 100000000

int main(void) {
    clock_t start, end;
    double time_taken;

    // Benchmarking a simple addition operation
    start = clock();
    for (long long i = 0; i < REPEATS; i++) {
        int a = 1;
        int b = 2;
        int c = a + b;
    }
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken for addition: %f seconds\n", time_taken);

    // Benchmarking a function call
    start = clock();
    for (long long i = 0; i < REPEATS; i++) {
        int a = 1;
        int b = 2;
        int c = add(a, b);
    }
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken for function call: %f seconds\n", time_taken);

    // Benchmarking a loop with a conditional statement
    start = clock();
    for (long long i = 0; i < REPEATS; i++) {
        int a = 1;
        int b = 2;
        int c = 0;
        if (a > b) {
            c = a;
        } else {
            c = b;
        }
    }
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken for loop with conditional: %f seconds\n", time_taken);

    // Benchmarking a floating-point operation
    start = clock();
    for (long long i = 0; i < REPEATS; i++) {
        double a = 1.0;
        double b = 2.0;
        double c = a * b;
    }
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken for floating-point operation: %f seconds\n", time_taken);

    // Benchmarking a memory allocation
    start = clock();
    for (long long i = 0; i < REPEATS; i++) {
        int *ptr = (int *)malloc(sizeof(int));
        *ptr = 1;
        free(ptr);
    }
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken for memory allocation: %f seconds\n", time_taken);

    return 0;
}

int add(int a, int b) {
    return a + b;
}