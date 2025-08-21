//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000
#define REPETITIONS 10000

// Define a data structure to store the benchmark results
typedef struct {
    double elapsed_time;
    long iterations;
} benchmark_result;

// Define a function to perform a simple computation
double compute_something(int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += i;
    }
    return sum;
}

// Define a function to run a benchmark
benchmark_result run_benchmark(void (*function)(int), int n) {
    // Get the current time
    clock_t start_time = clock();

    // Run the function multiple times
    for (int i = 0; i < REPETITIONS; i++) {
        function(n);
    }

    // Get the current time again
    clock_t end_time = clock();

    // Calculate the elapsed time
    double elapsed_time = (double) (end_time - start_time) / CLOCKS_PER_SEC;

    // Calculate the number of iterations per second
    long iterations = (long) (REPETITIONS / elapsed_time);

    // Return the benchmark result
    return (benchmark_result) { .elapsed_time = elapsed_time, .iterations = iterations };
}

// Define a function to print a benchmark result
void print_benchmark_result(benchmark_result result) {
    printf("Elapsed time: %.6f seconds\n", result.elapsed_time);
    printf("Iterations per second: %ld\n", result.iterations);
}

// Define the main function
int main() {
    // Run the benchmark
    benchmark_result result = run_benchmark(compute_something, ARRAY_SIZE);

    // Print the benchmark result
    print_benchmark_result(result);

    return 0;
}