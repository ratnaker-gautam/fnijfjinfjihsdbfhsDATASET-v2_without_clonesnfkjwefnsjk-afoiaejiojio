//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Let's define a function to measure the execution time of a code block.
double measure_time(void (*func)(void), int iterations) {
    clock_t start = clock();
    for (int i = 0; i < iterations; ++i) {
        func();
    }
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}

// Now, let's define a few functions to benchmark:
void func_1(void) {
    // This function performs a simple calculation.
    int a = 10, b = 20;
    int result = a + b;
}

void func_2(void) {
    // This function performs a more complex calculation.
    int a = 10, b = 20, c = 30;
    int result = a * b + c;
}

void func_3(void) {
    // This function performs a simple loop.
    int sum = 0;
    for (int i = 0; i < 1000; ++i) {
        sum += i;
    }
}

void func_4(void) {
    // This function performs a more complex loop.
    int sum = 0;
    for (int i = 0; i < 1000; ++i) {
        for (int j = 0; j < 1000; ++j) {
            sum += i * j;
        }
    }
}

// Let's create a small benchmark suite:
struct benchmark {
    char *name;
    void (*func)(void);
    int iterations;
};

struct benchmark benchmarks[] = {
    {"func_1", func_1, 1000000},
    {"func_2", func_2, 1000000},
    {"func_3", func_3, 1000000},
    {"func_4", func_4, 1000000},
};

// And finally, let's run the benchmarks and print the results:
int main(void) {
    printf("Benchmark results:\n");
    for (int i = 0; i < 4; ++i) {
        double time = measure_time(benchmarks[i].func, benchmarks[i].iterations);
        printf("%s: %f seconds\n", benchmarks[i].name, time);
    }
    return 0;
}