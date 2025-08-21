//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_RUNS 10
#define ARRAY_SIZE 100000

void fill_array(double *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = (double)rand() / RAND_MAX;
    }
}

double calculate_mean(double *array, size_t size) {
    double sum = 0.0;
    for (size_t i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum / size;
}

double calculate_variance(double *array, size_t size, double mean) {
    double sum_squared_diff = 0.0;
    for (size_t i = 0; i < size; i++) {
        double diff = array[i] - mean;
        sum_squared_diff += diff * diff;
    }
    return sum_squared_diff / size;
}

double calculate_standard_deviation(double variance) {
    return sqrt(variance);
}

void benchmark_statistics() {
    double *data = malloc(ARRAY_SIZE * sizeof(double));
    if (data == NULL) {
        perror("Failed to allocate memory for data array");
        exit(EXIT_FAILURE);
    }

    clock_t start, end;
    double cpu_time_used;
    double mean, variance, stddev;

    for (int i = 0; i < NUM_RUNS; i++) {
        fill_array(data, ARRAY_SIZE);

        start = clock();
        mean = calculate_mean(data, ARRAY_SIZE);
        variance = calculate_variance(data, ARRAY_SIZE, mean);
        stddev = calculate_standard_deviation(variance);
        end = clock();

        cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

        printf("Run %d:\n", i + 1);
        printf("Mean: %f\n", mean);
        printf("Variance: %f\n", variance);
        printf("Standard Deviation: %f\n", stddev);
        printf("Time taken: %f seconds\n\n", cpu_time_used);
    }

    free(data);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    benchmark_statistics();
    return 0;
}