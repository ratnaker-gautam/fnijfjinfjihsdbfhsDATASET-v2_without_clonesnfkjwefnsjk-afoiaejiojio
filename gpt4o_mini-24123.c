//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 1000000 // Size of the array for testing
#define ITERATIONS 10 // Number of iterations for benchmarking

void fill_array(double *array, size_t size) {
    for (size_t i = 0; i < size; ++i) {
        array[i] = (double)(rand() % 1000) / 10.0;
    }
}

double calculate_sum(double *array, size_t size) {
    double sum = 0.0;
    for (size_t i = 0; i < size; ++i) {
        sum += array[i];
    }
    return sum;
}

double calculate_mean(double *array, size_t size) {
    double sum = calculate_sum(array, size);
    return sum / (double)size;
}

double calculate_variance(double *array, size_t size, double mean) {
    double variance = 0.0;
    for (size_t i = 0; i < size; ++i) {
        double diff = array[i] - mean;
        variance += diff * diff;
    }
    return variance / (double)size;
}

double calculate_standard_deviation(double variance) {
    return sqrt(variance);
}

void benchmark_statistics() {
    double *array = (double *)malloc(ARRAY_SIZE * sizeof(double));
    if (!array) {
        fprintf(stderr, "Memory allocation failed!\n");
        return;
    }

    struct timespec start, end;
    double total_time = 0.0;

    for (int i = 0; i < ITERATIONS; ++i) {
        fill_array(array, ARRAY_SIZE);
        
        clock_gettime(CLOCK_MONOTONIC, &start);
        double mean = calculate_mean(array, ARRAY_SIZE);
        double variance = calculate_variance(array, ARRAY_SIZE, mean);
        double stddev = calculate_standard_deviation(variance);
        clock_gettime(CLOCK_MONOTONIC, &end);

        double elapsed_time = (end.tv_sec - start.tv_sec) + 
                              (end.tv_nsec - start.tv_nsec) / 1e9;
        total_time += elapsed_time;

        printf("Iteration %d:\n", i + 1);
        printf("Mean: %f\n", mean);
        printf("Variance: %f\n", variance);
        printf("Standard Deviation: %f\n", stddev);
        printf("Time taken: %f seconds\n\n", elapsed_time);
    }

    printf("Average time taken over %d iterations: %f seconds\n", 
           ITERATIONS, total_time / ITERATIONS);

    free(array);
}

int main() {
    srand(time(NULL)); // Seed random number generator
    printf("Benchmarking Statistics Calculation...\n");
    benchmark_statistics();
    return 0;
}