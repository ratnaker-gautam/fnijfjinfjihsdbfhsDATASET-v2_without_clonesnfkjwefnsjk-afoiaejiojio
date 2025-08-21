//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 100000
#define NUM_TRIALS 10

void generate_random_array(double *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = (double)rand() / RAND_MAX * 100.0; // Random values between 0 and 100
    }
}

double calculate_average(double *array, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum / size;
}

double calculate_standard_deviation(double *array, int size, double average) {
    double sum_variance = 0.0;
    for (int i = 0; i < size; i++) {
        sum_variance += pow(array[i] - average, 2);
    }
    return sqrt(sum_variance / size);
}

void benchmark_function(void (*func)(double*, int), double *array, int size, const char *label) {
    clock_t start, end;
    double cpu_time_used;

    start = clock();
    func(array, size);
    end = clock();

    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("%s took %f seconds to execute.\n", label, cpu_time_used);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    double *array = (double *)malloc(ARRAY_SIZE * sizeof(double));
    if (array == NULL) {
        fprintf(stderr, "Failed to allocate memory.\n");
        return EXIT_FAILURE;
    }

    printf("=== Array Benchmarking Program ===\n");
    printf("Generating random array of size %d...\n", ARRAY_SIZE);
    generate_random_array(array, ARRAY_SIZE);

    printf("Calculating average...\n");
    benchmark_function((void (*)(double*, int))calculate_average, array, ARRAY_SIZE, "Average Calculation");

    double avg = calculate_average(array, ARRAY_SIZE);
    printf("Calculated Average: %f\n", avg);

    printf("Calculating standard deviation...\n");
    benchmark_function((void (*)(double*, int))calculate_standard_deviation, array, ARRAY_SIZE, "Standard Deviation Calculation");

    double std_dev = calculate_standard_deviation(array, ARRAY_SIZE, avg);
    printf("Calculated Standard Deviation: %f\n", std_dev);

    printf("Performing %d benchmark trials...\n", NUM_TRIALS);
    for (int i = 0; i < NUM_TRIALS; i++) {
        printf("\nTrial %d:\n", i + 1);
        generate_random_array(array, ARRAY_SIZE);
        
        // Measure average calculation
        benchmark_function((void (*)(double*, int))calculate_average, array, ARRAY_SIZE, "Average Calculation");
        
        avg = calculate_average(array, ARRAY_SIZE);
        printf("Average at Trial %d: %f\n", i + 1, avg);

        // Measure standard deviation calculation
        benchmark_function((void (*)(double*, int))calculate_standard_deviation, array, ARRAY_SIZE, "Standard Deviation Calculation");
        
        std_dev = calculate_standard_deviation(array, ARRAY_SIZE, avg);
        printf("Standard Deviation at Trial %d: %f\n", i + 1, std_dev);
    }

    free(array);
    return EXIT_SUCCESS;
}