//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 1000000
#define NUM_RUNS 10

// Function to fill the array with random integers
void fill_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;  // Random numbers between 0 and 99
    }
}

// Function to calculate the sum of an array
int calculate_sum(int *arr, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
        
        // Paranoid check
        if (sum < 0) {
            fprintf(stderr, "Error: Sum overflow detected at index %d\n", i);
            exit(EXIT_FAILURE);
        }
    }
    return sum;
}

// Function for benchmarking
void benchmark_sum() {
    int *arr = (int *)malloc(SIZE * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for the array.\n");
        exit(EXIT_FAILURE);
    }

    fill_array(arr, SIZE);

    clock_t start, end;
    double cpu_time_used;
    long total_sum = 0;

    for (int i = 0; i < NUM_RUNS; i++) {
        start = clock();
        int result = calculate_sum(arr, SIZE);
        end = clock();

        // Log results
        cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("Run %d: Sum = %d, Time taken = %f seconds\n", i + 1, result, cpu_time_used);
        
        // Paranoid check for total_sum
        if (result < 0) {
            fprintf(stderr, "Error: Illegal sum encountered in run %d\n", i + 1);
            free(arr);
            exit(EXIT_FAILURE);
        }
        total_sum += result;
    }

    // Final sum validation
    printf("Cumulative sum across runs: %ld\n", total_sum);

    free(arr);
}

int main() {
    srand(time(0));  // Seed the random number generator

    printf("Starting Benchmarking of Array Sum Calculation...\n");
    
    // Start benchmarking
    benchmark_sum();

    printf("Benchmarking completed successfully.\n");
    return 0;
}