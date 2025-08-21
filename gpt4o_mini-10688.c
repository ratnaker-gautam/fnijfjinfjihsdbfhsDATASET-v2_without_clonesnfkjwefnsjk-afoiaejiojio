//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_RUNS 10000

void computeMean(double *values, size_t size, double *mean) {
    double sum = 0.0;
    for (size_t i = 0; i < size; i++) {
        sum += values[i];
    }
    *mean = sum / size;
}

void computeVariance(double *values, size_t size, double mean, double *variance) {
    double sum = 0.0;
    for (size_t i = 0; i < size; i++) {
        sum += (values[i] - mean) * (values[i] - mean);
    }
    *variance = sum / size;
}

void computeStandardDeviation(double variance, double *stddev) {
    *stddev = sqrt(variance);
}

void benchmarkFunction(void (*func)(int), int arg) {
    clock_t start = clock();
    func(arg);
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Function executed in: %f seconds\n", time_spent);
}

void sampleFunction(int n) {
    volatile int sum = 0;  // Using volatile to avoid optimization
    for (int i = 0; i < n; i++) {
        sum += i;
    }
}

int main() {
    double runTimes[NUM_RUNS];
    int sampleSize = 10000; // Sample size for the function being tested

    // Collect benchmark data
    for (int i = 0; i < NUM_RUNS; i++) {
        clock_t start = clock();
        sampleFunction(sampleSize);
        clock_t end = clock();
        runTimes[i] = (double)(end - start) / CLOCKS_PER_SEC;
    }

    // Calculate statistics
    double mean, variance, stddev;
    computeMean(runTimes, NUM_RUNS, &mean);
    computeVariance(runTimes, NUM_RUNS, mean, &variance);
    computeStandardDeviation(variance, &stddev);

    // Output results
    printf("Benchmark Results for the sample function:\n");
    printf("Number of Runs: %d\n", NUM_RUNS);
    printf("Sample Size: %d\n", sampleSize);
    printf("Mean Execution Time: %f seconds\n", mean);
    printf("Variance of Execution Time: %f seconds^2\n", variance);
    printf("Standard Deviation of Execution Time: %f seconds\n", stddev);

    // Example of running the benchmark function
    benchmarkFunction(sampleFunction, sampleSize);

    return 0;
}