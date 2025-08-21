//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SAMPLE_SIZE 1000000

void generate_random_data(double* data, size_t size) {
    for (size_t i = 0; i < size; i++) {
        data[i] = (double)rand() / RAND_MAX; // Random values between 0 and 1
    }
}

double calculate_mean(const double* data, size_t size) {
    double sum = 0.0;
    for (size_t i = 0; i < size; i++) {
        sum += data[i];
    }
    return sum / size;
}

double calculate_variance(const double* data, size_t size, double mean) {
    double variance_sum = 0.0;
    for (size_t i = 0; i < size; i++) {
        variance_sum += (data[i] - mean) * (data[i] - mean);
    }
    return variance_sum / size;
}

double calculate_standard_deviation(double variance) {
    return sqrt(variance);
}

void benchmark_statistics_calculation() {
    double* data = malloc(SAMPLE_SIZE * sizeof(double));
    
    if (data == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    
    // Seed the random number generator
    srand(time(NULL));

    // Generate random data
    generate_random_data(data, SAMPLE_SIZE);
    
    clock_t start, end;
    
    // Measure time for mean calculation
    start = clock();
    double mean = calculate_mean(data, SAMPLE_SIZE);
    end = clock();
    
    double mean_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    
    // Measure time for variance calculation
    start = clock();
    double variance = calculate_variance(data, SAMPLE_SIZE, mean);
    end = clock();
    
    double variance_time = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Measure time for standard deviation calculation
    start = clock();
    double standard_deviation = calculate_standard_deviation(variance);
    end = clock();
    
    double stddev_time = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Print the results
    printf("Data sample size: %zu\n", SAMPLE_SIZE);
    printf("Mean: %f\n", mean);
    printf("Variance: %f\n", variance);
    printf("Standard Deviation: %f\n", standard_deviation);
    
    // Print benchmarking results
    printf("Time taken to calculate mean: %f seconds\n", mean_time);
    printf("Time taken to calculate variance: %f seconds\n", variance_time);
    printf("Time taken to calculate standard deviation: %f seconds\n", stddev_time);
    
    // Free the allocated memory
    free(data);
}

int main() {
    // Perform benchmark for statistics calculation
    benchmark_statistics_calculation();
    return 0;
}