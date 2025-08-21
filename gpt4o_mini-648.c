//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 100000

void fillArray(int *arr, int size);
double calculateMean(int *arr, int size);
double calculateStandardDeviation(int *arr, int size, double mean);
void printBenchmarks(double time_taken, double mean, double stddev);

int main() {
    // Initialize benchmarking parameters
    clock_t start, end;
    double cpu_time_used;

    int *data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    
    if (data == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    // Start benchmarking
    start = clock();
    
    // Fill the array with random integers
    fillArray(data, ARRAY_SIZE);

    // Calculate mean
    double mean = calculateMean(data, ARRAY_SIZE);
    
    // Calculate standard deviation
    double stddev = calculateStandardDeviation(data, ARRAY_SIZE, mean);
    
    // End benchmarking
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Print results
    printBenchmarks(cpu_time_used, mean, stddev);

    // Clean up
    free(data);

    return EXIT_SUCCESS;
}

void fillArray(int *arr, int size) {
    // Seed for random number generation
    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Fill with random numbers 0-99
    }
}

double calculateMean(int *arr, int size) {
    double sum = 0.0;

    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }

    return sum / size;
}

double calculateStandardDeviation(int *arr, int size, double mean) {
    double sum_squared_diff = 0.0;

    for (int i = 0; i < size; i++) {
        sum_squared_diff += (arr[i] - mean) * (arr[i] - mean);
    }

    return sqrt(sum_squared_diff / size);
}

void printBenchmarks(double time_taken, double mean, double stddev) {
    // Create mesmerizing output
    printf("*********************************************************\n");
    printf("*             Benchmark Results: A Journey Through        *\n");
    printf("*********************************************************\n");
    printf("🔹 Time Taken: %.8f seconds\n", time_taken);
    printf("🔹 Calculated Mean: %.2f\n", mean);
    printf("🔹 Standard Deviation: %.2f\n", stddev);
    printf("*********************************************************\n");
    printf("*                 Embrace the Numbers!                  *\n");
    printf("*********************************************************\n");
}