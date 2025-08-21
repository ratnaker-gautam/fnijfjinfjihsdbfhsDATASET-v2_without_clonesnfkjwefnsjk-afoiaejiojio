//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 10000

void initialize_array(double *array, int size) {
    for(int i = 0; i < size; i++) {
        array[i] = (double)(rand() % 10000) / 100.0; // Random values between 0.0 and 100.0
    }
}

double array_sum(double *array, int size) {
    double sum = 0.0;
    for(int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

double array_average(double *array, int size) {
    double sum = array_sum(array, size);
    return sum / size;
}

double array_variance(double *array, int size, double average) {
    double variance = 0.0;
    for(int i = 0; i < size; i++) {
        variance += pow(array[i] - average, 2);
    }
    return variance / size;
}

double array_standard_deviation(double variance) {
    return sqrt(variance);
}

void benchmark_function(void (*func)(double*, int), double *array, int size) {
    clock_t start_time, end_time;
    start_time = clock();
    
    func(array, size);
    
    end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Time taken for function execution: %f seconds\n", time_taken);
}

void benchmark_all(double *array, int size) {
    double average, variance, stddev;

    printf("Benchmarking array operations:\n");

    benchmark_function((void (*)(double*, int)) array_sum, array, size);
    
    average = array_average(array, size);
    printf("Average: %f\n", average);

    variance = array_variance(array, size, average);
    printf("Variance: %f\n", variance);

    stddev = array_standard_deviation(variance);
    printf("Standard Deviation: %f\n", stddev);
}

int main() {
    srand(time(NULL)); // Seed random number generator
    double *array = malloc(sizeof(double) * ARRAY_SIZE);
    if (array == NULL) {
        perror("Failed to allocate memory");
        return EXIT_FAILURE;
    }

    initialize_array(array, ARRAY_SIZE);
    benchmark_all(array, ARRAY_SIZE);
    
    free(array); // Don't forget to free allocated memory
    return EXIT_SUCCESS;
}