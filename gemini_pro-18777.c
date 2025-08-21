//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure to hold the results of a benchmark
typedef struct {
    double time;
    long long iterations;
} BenchmarkResult;

// Define a function to run a benchmark
BenchmarkResult run_benchmark(void (*func)(void), long long iterations) {
    // Get the start time
    clock_t start = clock();

    // Run the benchmark
    for (long long i = 0; i < iterations; i++) {
        func();
    }

    // Get the end time
    clock_t end = clock();

    // Calculate the time taken
    double time = (double)(end - start) / CLOCKS_PER_SEC;

    // Return the results
    return (BenchmarkResult){time, iterations};
}

// Define the functions to be benchmarked
void happy_function() {
    printf("😁\n");
}

void sad_function() {
    printf("😞\n");
}

int main() {
    // Run the benchmarks
    BenchmarkResult happy_result = run_benchmark(happy_function, 100000000);
    BenchmarkResult sad_result = run_benchmark(sad_function, 100000000);

    // Print the results
    printf("Happy function:\n");
    printf("  Time: %f seconds\n", happy_result.time);
    printf("  Iterations: %lld\n", happy_result.iterations);

    printf("Sad function:\n");
    printf("  Time: %f seconds\n", sad_result.time);
    printf("  Iterations: %lld\n", sad_result.iterations);

    return 0;
}