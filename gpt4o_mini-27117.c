//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 100000

void fill_array(double *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = (double)(rand() % 100000) / 100.0; // Fill with random values
    }
}

double calculate_mean(double *array, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum / size;
}

double calculate_variance(double *array, int size, double mean) {
    double variance = 0.0;
    for (int i = 0; i < size; i++) {
        variance += (array[i] - mean) * (array[i] - mean);
    }
    return variance / size;
}

void benchmark_function(void (*func)(double*, int), double *array, int size, const char *func_name) {
    clock_t start = clock();
    func(array, size);
    clock_t end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Function '%s' took %f seconds to execute\n", func_name, time_taken);
}

void perform_benchmarks() {
    double *array = (double*)malloc(ARRAY_SIZE * sizeof(double));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    // Randomize the seed
    srand(time(NULL));

    // Fill the array
    fill_array(array, ARRAY_SIZE);

    // Benchmark mean calculation
    double mean = calculate_mean(array, ARRAY_SIZE);
    benchmark_function(calculate_mean, array, ARRAY_SIZE, "calculate_mean");

    // Benchmark variance calculation
    benchmark_function((void(*)(double*, int))calculate_variance, array, ARRAY_SIZE, "calculate_variance");

    // Benchmark mean calculation
    double variance = calculate_variance(array, ARRAY_SIZE, mean);
    benchmark_function((void(*)(double*, int))calculate_variance, array, ARRAY_SIZE, "calculate_variance with mean");

    free(array);
}

int main() {
    printf("Welcome to the Peaceful Array Benchmarking Program!\n");
    printf("Gathering data and measuring the performance...\n");
    perform_benchmarks();
    printf("Benchmarking complete. Thank you for participating in this tranquil coding journey!\n");
    return 0;
}