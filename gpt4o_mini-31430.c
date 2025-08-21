//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 1000000

void fill_array(double *array, int size);
double calculate_mean(double *array, int size);
double calculate_variance(double *array, int size, double mean);

int main() {
    // Setup for benchmarking
    clock_t start, end;
    double cpu_time_used;
    
    // Allocate memory for the array
    double *data = (double *)malloc(ARRAY_SIZE * sizeof(double));
    
    if(data == NULL) {
        perror("Unable to allocate memory!");
        return EXIT_FAILURE;
    }

    // Start the timer
    start = clock();

    // Fill the array with random double values
    fill_array(data, ARRAY_SIZE);
    
    // Calculate mean
    double mean = calculate_mean(data, ARRAY_SIZE);
    
    // Calculate variance
    double variance = calculate_variance(data, ARRAY_SIZE, mean);
    
    // Stop the timer
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Display results
    printf("Data Size: %d\n", ARRAY_SIZE);
    printf("Mean: %.5f\n", mean);
    printf("Variance: %.5f\n", variance);
    printf("Time taken: %f seconds\n", cpu_time_used);

    // Free allocated memory
    free(data);
    
    return 0;
}

// Function to fill the array with random double values
void fill_array(double *array, int size) {
    srand(time(NULL)); // Seed random number generator
    
    for(int i = 0; i < size; i++) {
        array[i] = (double)rand() / (double)(RAND_MAX) * 100.0; // Random double between 0 and 100
    }
}

// Function to calculate the mean of an array
double calculate_mean(double *array, int size) {
    double sum = 0.0;
    
    for(int i = 0; i < size; i++) {
        sum += array[i];
    }
    
    return sum / size;
}

// Function to calculate the variance of an array
double calculate_variance(double *array, int size, double mean) {
    double sum_squared_diff = 0.0;
    
    for(int i = 0; i < size; i++) {
        sum_squared_diff += (array[i] - mean) * (array[i] - mean);
    }
    
    return sum_squared_diff / size;
}