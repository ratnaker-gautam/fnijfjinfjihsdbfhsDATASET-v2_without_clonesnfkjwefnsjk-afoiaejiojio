//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 1000000

void fill_array(double *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = (double)rand() / RAND_MAX;
    }
}

double compute_mean(double *array, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum / size;
}

double compute_variance(double *array, int size, double mean) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += (array[i] - mean) * (array[i] - mean);
    }
    return sum / size;
}

double compute_standard_deviation(double variance) {
    return sqrt(variance);
}

void benchmark_computation() {
    double *data_array = (double *)malloc(ARRAY_SIZE * sizeof(double));
    if (data_array == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    fill_array(data_array, ARRAY_SIZE);

    clock_t start_time, end_time;

    // Measure mean computation time
    start_time = clock();
    double mean = compute_mean(data_array, ARRAY_SIZE);
    end_time = clock();
    double mean_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Mean: %f, Computation Time: %f seconds\n", mean, mean_time);

    // Measure variance computation time
    start_time = clock();
    double variance = compute_variance(data_array, ARRAY_SIZE, mean);
    end_time = clock();
    double variance_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Variance: %f, Computation Time: %f seconds\n", variance, variance_time);

    // Measure standard deviation computation time
    start_time = clock();
    double stddev = compute_standard_deviation(variance);
    end_time = clock();
    double stddev_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Standard Deviation: %f, Computation Time: %f seconds\n", stddev, stddev_time);

    free(data_array);
}

int main() {
    srand(time(NULL));
    printf("Benchmarking Statistical Computations...\n");
    benchmark_computation();
    return 0;
}